#include <stdio.h>

static void _set_envtools(const char *path, char *offset, char *envsize, char *blocksize, int nums, char *offset2)
{
	if (!path || !offset || !envsize)
		return;
	FILE *fp = fopen("/tmp/fw_env.config", "wb");
	if (fp) {
		if (!blocksize) {
			fprintf(fp, "%s\t%s\t%s\t%s\n", path, offset, envsize);
		} else {
			if (nums)
				fprintf(fp, "%s\t%s\t%s\t%s\t%d\n", path, offset, envsize, blocksize, nums);
			else
				fprintf(fp, "%s\t%s\t%s\t%s\n", path, offset, envsize, blocksize);
		}
		fclose(fp);
	}
}

void set_emmc_envtools(const char *path, char *offset, char *envsize)
{
	_set_envtools(path, offset, envsize, NULL, 0, NULL);
}

void set_envtools(int mtd, char *offset, char *envsize, char *blocksize, int nums, char *offset2)
{
	char m[32];
	sprintf(m, "/dev/mtd%d", mtd);
	_set_envtools(m, offset, envsize, blocksize, nums, offset2);
}
