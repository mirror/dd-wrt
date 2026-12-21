
NDPI_STATIC int nhash_ja4_proc_open(struct inode *inode, struct file *file);
NDPI_STATIC int nhash_sha1_proc_open(struct inode *inode, struct file *file);
NDPI_STATIC ssize_t nhash_proc_read(struct file *file, char __user *buf, size_t count, loff_t *ppos);
NDPI_STATIC ssize_t nhash_proc_write(struct file *file, const char __user *buffer, size_t length, loff_t *loff);
NDPI_STATIC int nhash_proc_close(struct inode *inode, struct file *file);
NDPI_STATIC int parse_ndpi_hash(struct ndpi_net *n,char *cmd);

