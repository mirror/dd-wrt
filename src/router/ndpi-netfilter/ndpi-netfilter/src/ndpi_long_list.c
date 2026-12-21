
#include <linux/kernel.h> /* Needed for KERN_ALERT       */
#include <linux/list.h>
#include <linux/vmalloc.h>
#include <linux/slab.h>
#include <linux/string.h>

#include "ndpi_long_list.h"

#ifdef A_LIST_DBG
static int id_block=1;
#endif

static struct a_list *a_list_insert(struct long_list *ll);
static int _long_list_delete(struct long_list *ll,struct a_list *t,int index);
static struct a_list * _long_list_next(struct long_list *ll);


static inline int _long_list_space(struct a_list *t) {
	int ret = A_LIST_SIZE - t->counter;
	if(t->counter > A_LIST_SIZE || ret > A_LIST_SIZE) {
		pr_info("%s: BUG! "
#ifdef A_LIST_DBG
				"id:%d "
#endif
				"counter %d A_LIST_SIZE %d space %d\n",__func__,
#ifdef A_LIST_DBG
				t->id,
#endif
				t->counter,A_LIST_SIZE,ret);
		return 0;
	}
	return ret;
}

static inline void _long_list_reset(struct long_list *ll) {
	ll->curr   = NULL;
	ll->index  = A_LIST_SIZE;
}

struct long_list *long_list_init(struct long_list *ll) {
	spin_lock_init(&ll->lock);
	INIT_LIST_HEAD(&ll->list);
	INIT_LIST_HEAD(&ll->cache);
	_long_list_reset(ll);
	ll->allocated = 0;
	ll->counter   = 0;
	ll->cache_cnt = 0;
	return ll;
}

static void a_list_free(struct long_list *ll, struct a_list *tmp) {
	list_del(&tmp->list);
	ll->allocated --;
	if(ll->cache_cnt < A_LIST_CACHE) {
		list_add(&tmp->list,&ll->cache);
		ll->cache_cnt++;
	} else {
		kfree(tmp);
	}
}

/*
 * ll->lock must be locked!
 * ll->lock unlocked if no memory
 */
static struct a_list *a_list_alloc(struct long_list *ll) {
	struct a_list *t;
	t = list_first_entry_or_null(&ll->cache, struct a_list,list);
	if(!t) {
		spin_unlock_bh(&ll->lock);
		t = kmalloc(sizeof(struct a_list),GFP_ATOMIC);
		if(!t) return NULL; 
		spin_lock_bh(&ll->lock);
	} else {
		list_del(&t->list);
		ll->cache_cnt--;
	}
	return t;
}

/* 
 * return new empty array
 * ll->lock must be locked!
 * ll->lock unlocked if no memory
 */

static struct a_list *a_list_insert(struct long_list *ll) {
	struct a_list *t;

	t = a_list_alloc(ll);
	if(t == NULL) return t; 
	
	INIT_LIST_HEAD(&t->list);
#ifdef A_LIST_DBG
	t->id = id_block++;
#endif
	t->head    = A_LIST_SIZE;
	t->data[A_LIST_SIZE] = NULL;
	t->counter = 0;
	ll->allocated++;
	list_add(&t->list,&ll->list);
	return t;
}

/*
 * return:
 *  0 - success
 *  1 - no memory
 */

int long_list_insert(struct long_list *ll,void *data) {
	struct a_list *t;

	spin_lock_bh(&ll->lock);
	if(list_empty(&ll->list)) {
		t = a_list_insert(ll);
		if(!t) return 1;
	} else 
		t = list_first_entry(&ll->list,struct a_list, list);

	if(!t->head) {
		t = a_list_insert(ll);
		if(!t) return 1;
	}
	t->data[--t->head] = data;
	t->counter++;
	ll->counter++;
	spin_unlock_bh(&ll->lock);
	return 0;
}

/*
 * return
 *   0: no data
 *   1: simple delete
 *   2: long delete
 */

static int _long_list_delete(struct long_list *ll,struct a_list *t,int index) {
	void *data;
	int ret = 0;
	spin_lock_bh(&ll->lock);

	if(ll->curr && ll->curr == t && ll->index == index) {
		_long_list_next(ll);
	}
	do {
		data = xchg(&t->data[index],NULL);
		if(!data) break;
		ll->counter--;
		t->counter--;
		if(t->counter) { // nonempty block
			if(index > t->head) { // delete not first element? 
				t->data[index] = t->data[t->head++];
			}
			while(!t->data[t->head]) // move head if needed
				t->head++;
			if(t->head == A_LIST_SIZE)
				pr_err("%s: BUG! t->head  == A_LIST_SIZE\n",__func__);

			ret = 1;
			break;
		}
		a_list_free(ll,t);
		ret = 2;
	} while(0);
	spin_unlock_bh(&ll->lock);
	return ret;
}

int long_list_delete_current(struct long_list *ll) {
	return ll->curr ? _long_list_delete(ll,ll->curr,ll->index):0;
}

static struct a_list * _long_list_next(struct long_list *ll) {
	struct a_list *t;

	t = ll->curr;
	if(!t) return t;

	ll->index++;
	do {
		while(ll->index < A_LIST_SIZE) {
			if(t->data[ll->index])	return t;
			ll->index++;
		}
		if(ll->index >= A_LIST_SIZE) {
			if(list_is_last(&t->list,&ll->list)) {
				_long_list_reset(ll);
				return NULL;
			}
			t = ll->curr = list_next_entry(t, list);
			ll->index = ll->curr->head;
		}
	} while(1);
	return NULL;
}

struct a_list * long_list_next(struct long_list *ll) {
	struct a_list *t;
	spin_lock_bh(&ll->lock);
	t = _long_list_next(ll);
	spin_unlock_bh(&ll->lock);
	return t;
}

void * long_list_current(struct long_list *ll) {
	struct a_list *t;
	void *d = NULL;

	spin_lock_bh(&ll->lock);
	t = ll->curr;
	if(t) {
		d = t->data[ll->index];
		if(!d) {
			// pr_err("%s: BUG !ll->index %d:%d\n",__func__,t->id,ll->index);
			ll->curr = NULL;
			ll->index = A_LIST_SIZE;
		}
	}
	spin_unlock_bh(&ll->lock);
	return d;
}

void long_list_start(struct long_list *ll) {
	struct a_list *t;

	spin_lock_bh(&ll->lock);
	_long_list_reset(ll);
	t = list_first_entry_or_null(&ll->list,struct a_list, list);
	if(t) {
		ll->curr = t;
		ll->index = t->head;
	}
	spin_unlock_bh(&ll->lock);
}

void long_list_reset(struct long_list *ll) {
	spin_lock_bh(&ll->lock);
	_long_list_reset(ll);
	spin_unlock_bh(&ll->lock);
}

void long_list_free(struct long_list *ll) {
	struct a_list *t,*n;

	spin_lock_bh(&ll->lock);
	t = list_first_entry_or_null(&ll->list,struct a_list, list);
	while(t) {
		n = list_is_last(&t->list,&ll->list) ? NULL : list_next_entry(t, list);
		list_del(&t->list);
		ll->allocated--;
		if(t->counter) pr_info("%s: BUG! a_list data not empty (%d)\n",__func__,t->counter);
		kfree(t);
		t = n;
	}
	t = list_first_entry_or_null(&ll->cache,struct a_list, list);
	while(t) {
		n = list_is_last(&t->list,&ll->cache) ? NULL : list_next_entry(t, list);
		list_del(&t->list);
		ll->cache_cnt--;
		if(t->counter) pr_info("%s: BUG! a_list cache not empty (%d)\n",__func__,t->counter);
		kfree(t);
		t = n;
	}
	spin_unlock_bh(&ll->lock);
}

void long_list_dump(struct long_list *ll) {
	struct a_list *t;
	char buf[128];
	int i = 0,l = 0;

	spin_lock_bh(&ll->lock);
	t = list_first_entry_or_null(&ll->list,struct a_list, list);
	while(t) {
		l += snprintf(&buf[l],sizeof(buf)-1-l,"[%d/%3d]",
#ifdef A_LIST_DBG
				t->id,
#else
				i,
#endif
				t->counter); // *100/A_LIST_SIZE);
		if(l > 80) {
			pr_info("%s: %s\n",__func__,buf);
			l = 0;
		}
		if(list_is_last(&t->list,&ll->list)) break;
		t = list_next_entry(t, list);
		i++;
	}
	if(l)
		pr_info("%s: %s\n",__func__,buf);
	spin_unlock_bh(&ll->lock);
}

int _long_list_chead(struct long_list *ll) {
	struct a_list *t;
	int ret = 0;
	t = ll->curr;
	if(t) ret = ll->index == t->head;
	return ret;
}

int long_list_chead(struct long_list *ll) {
	int ret = 0;
	spin_lock_bh(&ll->lock);
	ret = _long_list_chead(ll);
	spin_unlock_bh(&ll->lock);
	return ret;
}

int _long_list_merge(struct long_list *ll, struct a_list *to,struct a_list *from) {
	int i_to,i_from,j,nhead,e_count;

	if(_long_list_space(to) <= from->counter) return -1;

	if(from->head + from->counter > A_LIST_SIZE) 
		return -1;

	e_count = from->counter;
	nhead = to->head - e_count;
	if(nhead < 0) 
		return -1;
	i_from = from->head;
	for(i_to=nhead, i_from = from->head, j = to->head; i_to < j; i_to++,i_from++) {
		void * e;
		if(i_from >= A_LIST_SIZE) return -1;
		if(i_to >= to->head) return -1;
		e = from->data[i_from];
		if(!e) return -1;
		to->data[i_to] = e;
	}
	to->head = nhead;
	from->head = i_from;
	to->counter += e_count;
	from->counter -= e_count;

	a_list_free(ll,from);
	// pr_info("%s: merge success\n",__func__);
	return 0;
}

static inline int ndpi_list_is_first(const struct list_head *list, const struct list_head *head)
{
	return list->prev == head;
}

void _long_list_current_may_merge(struct long_list *ll) {
	struct a_list *t,*n;

	while(1) {
		t = ll->curr;
		if(!t) return;
		if(ll->index != t->head) return;
		if(t->counter > A_LIST_SIZE/3) return;
		if(list_is_last(&t->list,&ll->list)) return;
		if(ndpi_list_is_first(&t->list,&ll->list)) return;
		n = list_next_entry(t, list);
		if(list_is_last(&n->list,&ll->list)) return;

		if(_long_list_space(n) <= t->counter) return;
		if(_long_list_merge(ll,n,t)) return;
		ll->curr = n;
		ll->index = n->head;
	}
}

void long_list_current_may_merge(struct long_list *ll) {
	spin_lock_bh(&ll->lock);
	_long_list_current_may_merge(ll);
	spin_unlock_bh(&ll->lock);
}


