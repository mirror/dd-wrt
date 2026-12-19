/*
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307, USA.
 *
 *   Copyright (C) 2020 embedd.ch 
 *   Copyright (C) 2020 Felix Fietkau <nbd@nbd.name> 
 *   Copyright (C) 2020 John Crispin <john@phrozen.org> 
 */

#include "usteer.h"
#include "remote.h"

/*
 * Maximum number of nested table and array levels in host_info and
 * node_info. The ubus replies wrap them in three more levels, this keeps
 * the JSON output well below the default depth limit of 32 in json-c.
 */
#define APMSG_BLOBMSG_MAX_DEPTH	16

static bool
check_blobmsg_list(struct blob_attr *data, size_t len, bool table, int depth)
{
	struct blob_attr *cur;
	size_t rem = len;

	if (depth > APMSG_BLOBMSG_MAX_DEPTH)
		return false;

	__blob_for_each_attr(cur, data, rem) {
		if (!blobmsg_check_attr_len(cur, table, rem))
			return false;

		if (blobmsg_type(cur) != BLOBMSG_TYPE_TABLE &&
		    blobmsg_type(cur) != BLOBMSG_TYPE_ARRAY)
			continue;

		if (!check_blobmsg_list(blobmsg_data(cur), blobmsg_data_len(cur),
					blobmsg_type(cur) == BLOBMSG_TYPE_TABLE,
					depth + 1))
			return false;
	}

	return true;
}

/*
 * host_info and node_info carry the entries of a blobmsg table in a plain
 * blob attribute. Validate them before they are used with the blobmsg
 * accessors or passed on to ubus clients.
 */
static struct blob_attr *
get_blobmsg_table_data(struct blob_attr *attr)
{
	if (!attr || blob_is_extended(attr) ||
	    !check_blobmsg_list(blob_data(attr), blob_len(attr), true, 0))
		return NULL;

	return attr;
}

bool parse_apmsg(struct apmsg *msg, struct blob_attr *data)
{
	static const struct blob_attr_info policy[__APMSG_MAX] = {
		[APMSG_ID] = { .type = BLOB_ATTR_INT32 },
		[APMSG_SEQ] = { .type = BLOB_ATTR_INT32 },
		[APMSG_NODES] = { .type = BLOB_ATTR_NESTED },
		[APMSG_HOST_INFO] = { .type = BLOB_ATTR_NESTED },
	};
	struct blob_attr *tb[__APMSG_MAX];

	if (!blob_parse_untrusted(data, blob_raw_len(data), tb, policy, __APMSG_MAX))
		return false;

	if (!tb[APMSG_ID] || !tb[APMSG_SEQ] || !tb[APMSG_NODES])
		return false;

	msg->id = blob_get_int32(tb[APMSG_ID]);
	msg->seq = blob_get_int32(tb[APMSG_SEQ]);
	msg->nodes = tb[APMSG_NODES];
	msg->host_info = get_blobmsg_table_data(tb[APMSG_HOST_INFO]);

	return true;
}

static int get_int32(struct blob_attr *attr)
{
	if (!attr)
		return 0;

	return blob_get_int32(attr);
}

bool parse_apmsg_node(struct apmsg_node *msg, struct blob_attr *data)
{
	static const struct blob_attr_info policy[__APMSG_NODE_MAX] = {
		[APMSG_NODE_NAME] = { .type = BLOB_ATTR_STRING },     
		[APMSG_NODE_SSID] = { .type = BLOB_ATTR_STRING },
		[APMSG_NODE_BSSID] = { .type = BLOB_ATTR_BINARY },
		[APMSG_NODE_FREQ] = { .type = BLOB_ATTR_INT32 },      [APMSG_NODE_N_ASSOC] = { .type = BLOB_ATTR_INT32 },
		[APMSG_NODE_MAX_ASSOC] = { .type = BLOB_ATTR_INT32 }, [APMSG_NODE_STATIONS] = { .type = BLOB_ATTR_NESTED },
		[APMSG_NODE_NOISE] = { .type = BLOB_ATTR_INT32 },     [APMSG_NODE_LOAD] = { .type = BLOB_ATTR_INT32 },
		[APMSG_NODE_RRM_NR] = { .type = BLOB_ATTR_NESTED },   [APMSG_NODE_NODE_INFO] = { .type = BLOB_ATTR_NESTED },
		[APMSG_NODE_CHANNEL] = { .type = BLOB_ATTR_INT32 },   [APMSG_NODE_OP_CLASS] = { .type = BLOB_ATTR_INT32 },
		[APMSG_NODE_N] = { .type = BLOB_ATTR_INT32 },	      [APMSG_NODE_VHT] = { .type = BLOB_ATTR_INT32 },
		[APMSG_NODE_HE] = { .type = BLOB_ATTR_INT32 },	      [APMSG_NODE_EHT] = { .type = BLOB_ATTR_INT32 },
	};
	struct blob_attr *tb[__APMSG_NODE_MAX];
	struct blob_attr *cur;

	if (!blob_parse_untrusted(data, blob_raw_len(data), tb, policy, __APMSG_NODE_MAX))
		return false;
	if (!tb[APMSG_NODE_NAME] || !tb[APMSG_NODE_BSSID] || blob_len(tb[APMSG_NODE_BSSID]) != 6 || !tb[APMSG_NODE_FREQ] ||
	    !tb[APMSG_NODE_N_ASSOC] || !tb[APMSG_NODE_STATIONS] || !tb[APMSG_NODE_SSID])
		return false;

	msg->name = blob_data(tb[APMSG_NODE_NAME]);
	msg->n_assoc = blob_get_int32(tb[APMSG_NODE_N_ASSOC]);
	msg->freq = blob_get_int32(tb[APMSG_NODE_FREQ]);
	msg->stations = tb[APMSG_NODE_STATIONS];
	msg->ssid = blob_data(tb[APMSG_NODE_SSID]);
	msg->bssid = blob_data(tb[APMSG_NODE_BSSID]);

	msg->noise = get_int32(tb[APMSG_NODE_NOISE]);
	msg->load = get_int32(tb[APMSG_NODE_LOAD]);
	msg->max_assoc = get_int32(tb[APMSG_NODE_MAX_ASSOC]);
	/* not mandatory */
	if (tb[APMSG_NODE_N])
		msg->n = get_int32(tb[APMSG_NODE_N]);
	if (tb[APMSG_NODE_VHT])
		msg->vht = get_int32(tb[APMSG_NODE_VHT]);
	if (tb[APMSG_NODE_HE])
		msg->he = get_int32(tb[APMSG_NODE_HE]);
	if (tb[APMSG_NODE_EHT])
		msg->he = get_int32(tb[APMSG_NODE_EHT]);
	if (tb[APMSG_NODE_CW])
		msg->cw = get_int32(tb[APMSG_NODE_CW]);
	msg->rrm_nr = NULL;

	if (tb[APMSG_NODE_CHANNEL] && tb[APMSG_NODE_OP_CLASS]) {
		msg->channel = blob_get_int32(tb[APMSG_NODE_CHANNEL]);
		msg->op_class = blob_get_int32(tb[APMSG_NODE_OP_CLASS]);
	}

	cur = tb[APMSG_NODE_RRM_NR];
	if (cur &&
	    blobmsg_check_array_len(blob_data(cur), BLOBMSG_TYPE_STRING,
				    blob_len(cur)) >= 0 &&
	    blobmsg_type(blob_data(cur)) == BLOBMSG_TYPE_ARRAY)
		msg->rrm_nr = blob_data(cur);

	msg->node_info = get_blobmsg_table_data(tb[APMSG_NODE_NODE_INFO]);

	return true;
}

bool parse_apmsg_sta(struct apmsg_sta *msg, struct blob_attr *data)
{
	static const struct blob_attr_info policy[__APMSG_STA_MAX] = {
		[APMSG_STA_ADDR] = { .type = BLOB_ATTR_BINARY },    [APMSG_STA_SIGNAL] = { .type = BLOB_ATTR_INT32 },
		[APMSG_STA_SEEN] = { .type = BLOB_ATTR_INT32 },	    [APMSG_STA_TIMEOUT] = { .type = BLOB_ATTR_INT32 },
		[APMSG_STA_CONNECTED] = { .type = BLOB_ATTR_INT8 }, [APMSG_STA_LAST_CONNECTED] = { .type = BLOB_ATTR_INT32 },
	};
	struct blob_attr *tb[__APMSG_STA_MAX];

	if (!blob_parse_untrusted(data, blob_raw_len(data), tb, policy, __APMSG_STA_MAX))
		return false;
	if (!tb[APMSG_STA_ADDR] || !tb[APMSG_STA_SIGNAL] || !tb[APMSG_STA_SEEN] || !tb[APMSG_STA_TIMEOUT] ||
	    !tb[APMSG_STA_CONNECTED] || !tb[APMSG_STA_LAST_CONNECTED])
		return false;

	if (blob_len(tb[APMSG_STA_ADDR]) != sizeof(msg->addr))
		return false;

	memcpy(msg->addr, blob_data(tb[APMSG_STA_ADDR]), sizeof(msg->addr));
	msg->signal = blob_get_int32(tb[APMSG_STA_SIGNAL]);
	msg->seen = blob_get_int32(tb[APMSG_STA_SEEN]);
	msg->timeout = blob_get_int32(tb[APMSG_STA_TIMEOUT]);
	msg->connected = blob_get_int8(tb[APMSG_STA_CONNECTED]);
	msg->last_connected = blob_get_int32(tb[APMSG_STA_LAST_CONNECTED]);

	return true;
}
