/*
 * mtd.c
 *
 * Copyright (C) 2006 - 2024 Sebastian Gottschall <s.gottschall@dd-wrt.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 *
 * $Id:
 */

#include <limits.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <errno.h>
#ifdef __UCLIBC__
	#include <error.h>
#endif
#include <time.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/param.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/reboot.h>
#include <sys/sysinfo.h>

#include <string.h>
#include <linux/version.h>

#if KERNEL_VERSION(2, 6, 0) <= LINUX_VERSION_CODE
	#define IS_KERNEL26 1
#else
	#define IS_KERNEL26 0
#endif

#if IS_KERNEL26
	#include <linux/mtd/mtd-abi.h>
#else
	#include <linux/mtd/mtd.h>
#endif

#include <trxhdr.h>
#include <crc.h>
#include <ddnvram.h>
#include <shutils.h>

#include <cy_conf.h>
#include <utils.h>

#include <endian.h>
#include <byteswap.h>
#include <mmcimage.h>

#if __BYTE_ORDER == __BIG_ENDIAN
	#define STORE32_LE(X) bswap_32(X)
#elif __BYTE_ORDER == __LITTLE_ENDIAN
	#define STORE32_LE(X) (X)
#else
	#error unkown endianness!
#endif

#ifndef OFFSETOF
	#define OFFSETOF(type, member) ((uint)(uintptr) & ((type *)0)->member)
#endif

#ifndef ROUNDUP
	#define ROUNDUP(x, y) ((((x) + ((y) - 1)) / (y)) * (y))
#endif

/* Netgear definitions */
#define NETGEAR_CRC_FAKE 1 //we fake checksum only over 4 bytes (HDR0)

#ifdef NETGEAR_CRC_FAKE
	#define NETGEAR_CRC_FAKE_LEN 0x00000004
	#define NETGEAR_CRC_FAKE_CHK 0x02C0010E
#else
static unsigned int calculate_checksum(int action, char *s, int size);
#endif
#define WGR614_LZMA_LOADER_SIZE 0x000919 //loader+400.lzma = 2329 bytes, please change if size changes!
#define FLASH_SIZE_4M 0x400000
#define FLASH_SIZE_8M 0x800000
#define CFE_SIZE_128K 0x020000
#define CFE_SIZE_256K 0x040000
#define NETGEAR_LEN_CHK_ADDR_4M 0x3AFFF8
#define NETGEAR_LEN_CHK_ADDR_8M 0x7AFFF8
#define NETGEAR_LEN_CHK_ADDR_8M_2 0x73FFF8
/* end */

/* Belkin series */
#define TRX_MAGIC_F7D3301 0x20100322 /* Belkin Share Max; router's birthday ? */
#define TRX_MAGIC_F7D3302 0x20090928 /* Belkin Share; router's birthday ? */
#define TRX_MAGIC_F7D4302 0x20091006 /* Belkin Play; router's birthday ? */
#define TRX_MAGIC_F5D8235V3 0x00017116 /* Belkin F7D8235V3 */
#define TRX_MAGIC_QA 0x12345678 /* Belkin: cfe: It's QA firmware */
/* end */

/* Netgear chk header */
#define NETGEAR_CHK_MAGIC 0x5E24232A

struct __attribute__((__packed__)) chk_header {
	uint32_t magic;
	uint32_t header_len;
	uint8_t reserved[8];
	uint32_t kernel_chksum;
	uint32_t rootfs_chksum;
	uint32_t kernel_len;
	uint32_t rootfs_len;
	uint32_t image_chksum;
	uint32_t header_chksum;
};
#include <asm/posix_types.h>

#ifndef MEMGETBADBLOCK
	#define MEMGETBADBLOCK _IOW('M', 11, __kernel_loff_t)
#endif
static int mtdtype = 0;

static int mtd_block_is_bad(int fd, int offset)
{
	int r = 0;
	loff_t o = offset;

	if (mtdtype == MTD_NANDFLASH) {
		r = ioctl(fd, MEMGETBADBLOCK, &o);
		if (r < 0) {
			dd_logerror("flash", "Failed to get erase block status");
			exit(1);
		}
	}
	return r;
}

/* 
 * Open an MTD device
 * @param       mtd     path to or partition name of MTD device
 * @param       flags   open() flags
 * @return      return value of open()
 */
static int mtd_open(const char *mtd, int flags)
{
	FILE *fp;
	char dev[PATH_MAX];
	int i;

	if ((fp = fopen("/proc/mtd", "r"))) {
		while (fgets(dev, sizeof(dev), fp)) {
			if (sscanf(dev, "mtd%d:", &i) && strstr(dev, mtd)) {
				if (!strcmp(mtd, "nvram") && strstr(dev, "nvram_cfe"))
					continue;
				snprintf(dev, sizeof(dev), "/dev/mtd/%d", i);
				fclose(fp);
				return open(dev, flags);
			}
		}
		fclose(fp);
	}

	return open(mtd, flags);
}

/* 
 * Erase an MTD device
 * @param       mtd     path to or partition name of MTD device
 * @return      0 on success and errno on failure
 */
int mtd_erase(const char *mtd)
{
	int mtd_fd;
	struct mtd_info_user mtd_info;
	struct erase_info_user erase_info;

	/* 
	 * char *et0; char *et1;
	 * 
	 * et0=nvram_safe_get("et0macaddr"); et1=nvram_safe_get("et1macaddr");
	 * et0=strdup(et0); et1=strdup(et1); 
	 */
	/* 
	 * Open MTD device 
	 */
	if ((mtd_fd = mtd_open(mtd, O_RDWR)) < 0) {
		perror(mtd);
		return errno;
	}

	/* 
	 * Get sector size 
	 */
	if (ioctl(mtd_fd, MEMGETINFO, &mtd_info) != 0) {
		perror(mtd);
		close(mtd_fd);
		return errno;
	}

	erase_info.length = mtd_info.erasesize;
	mtdtype = mtd_info.type;
	if (mtdtype == MTD_NANDFLASH)
		dd_loginfoverbose("flash", "Flash is NAND");
	for (erase_info.start = 0; erase_info.start < mtd_info.size; erase_info.start += mtd_info.erasesize) {
		dd_loginfoverbose("flash", "erase[%d]", erase_info.start);
		(void)ioctl(mtd_fd, MEMUNLOCK, &erase_info);
		if (mtd_block_is_bad(mtd_fd, erase_info.start)) {
			dd_logerror("flash", "\nSkipping bad block at 0x%08zx", erase_info.start);
			continue;
		}
		if (ioctl(mtd_fd, MEMERASE, &erase_info) != 0) {
			perror(mtd);
			close(mtd_fd);
			return errno;
		}
	}

	close(mtd_fd);
	dd_loginfoverbose("flash", "erase[%d]", erase_info.start);
	/* 
	 * nvram_set("et0macaddr",et0); nvram_set("et1macaddr",et1);
	 * nvram_commit(); free(et0); free(et1); 
	 */

	return 0;
}

typedef struct NETGEAR_IDS {
	int id;
	char *name;
	char *name2;
	char *name3;
};

static struct NETGEAR_IDS netgear_ids[] = {
	{ ROUTER_NETGEAR_WNR3500LV2, "U12H172T00_NETGEAR" },
	{ ROUTER_NETGEAR_WNDR4000, "U12H181T00_NETGEAR" },
	{ ROUTER_NETGEAR_R6200, "U12H192T00_NETGEAR" },
	{ ROUTER_NETGEAR_WNDR4500, "U12H189T00_NETGEAR" },
	{ ROUTER_NETGEAR_WNDR4500V2, "U12H224T00_NETGEAR" },
	{ ROUTER_NETGEAR_EX6200, "U12H269T00_NETGEAR" },
	{ ROUTER_NETGEAR_AC1450, "U12H240T99_NETGEAR" },
	{ ROUTER_NETGEAR_R6250, "U12H245T00_NETGEAR" },
	{ ROUTER_NETGEAR_R6300, "U12H218T00_NETGEAR" },
	{ ROUTER_NETGEAR_R6300V2, "U12H240T00_NETGEAR", "U12H240T70_NETGEAR" },
	{ ROUTER_NETGEAR_R6400, "U12H332T20_NETGEAR", "U12H332T30_NETGEAR", "U12H332T00_NETGEAR" },
	{ ROUTER_NETGEAR_R6400V2, "U12H332T20_NETGEAR", "U12H332T30_NETGEAR", "U12H332T00_NETGEAR" },
	{ ROUTER_NETGEAR_R6700V3, "U12H332T20_NETGEAR", "U12H332T30_NETGEAR", "U12H332T00_NETGEAR" },
	{ ROUTER_NETGEAR_R7000, "U12H270T00_NETGEAR", "U12H270T10_NETGEAR", "QU12H270T00_NETGEAR" },
	{ ROUTER_NETGEAR_R7000P, "U12H270T20_NETGEAR" },
	{ ROUTER_NETGEAR_R8000, "U12H315T00_NETGEAR" },
	{ ROUTER_NETGEAR_R8500, "U12H334T00_NETGEAR" }
};

extern int http_get(const char *server, char *buf, size_t count, off_t offset);

/* 
 * Write a file to an MTD device
 * @param       path    file to write or a URL
 * @param       mtd     path to or partition name of MTD device 
 * @return      0 on success and errno on failure
 */

struct img_info {
	uint32_t lenght;
	uint32_t CRC;
};

struct code_header2 {
	char magic[4];
	char res1[4]; // for extra magic
	char fwdate[3];
	char fwvern[3];
	char id[4]; // U2ND
	char hw_ver; // 0) for 4702, 1) for 4712, 2) for 4712L, 3) for 4704
	char res2;
	unsigned short flags;
	unsigned char res3[10];
} __attribute__((packed));

struct etrx_header {
	struct code_header2 code;
	struct trx_header trx;
} __attribute__((packed));

#define SQUASHFS_MAGIC 0x74717368

#define WRITE_BLOCKSIZE 65536



#define ALT_PART_NAME_LENGTH 16
#define NUM_ALT_PARTITION 16
struct per_part_info
{
	char name[ALT_PART_NAME_LENGTH];
	unsigned int primaryboot;  // for 0:HLOS and 0:rootfs this must be set to 1 to boot from secondary 0:HLOS_1 partition
};

typedef struct
{
#define _SMEM_DUAL_BOOTINFO_MAGIC_START			0xA3A2A1A0
#define _SMEM_DUAL_BOOTINFO_MAGIC_START_TRYMODE		0xA3A2A1A1
#define _SMEM_DUAL_BOOTINFO_MAGIC_END			0xB3B2B1B0

	/* Magic number for identification when reading from flash */
	unsigned int magic_start;
	/* upgradeinprogress indicates to attempting the upgrade */
	unsigned int    age;
	/* numaltpart indicate number of alt partitions */
	unsigned int    numaltpart;

	struct per_part_info per_part_entry[NUM_ALT_PARTITION];

	unsigned int magic_end;

} qca_smem_bootconfig_info_t;



static int mmc_write_main(int argc, char *argv[])
{
	size_t erase_info_start;
	size_t erase_info_length;

	struct sysinfo info;
	struct trx_header trx;
	unsigned int crc;
	int squashfound = 0;
	unsigned int crc_data = 0;
	unsigned int data_len = 0;
	unsigned int cal_chksum = 0;
	FILE *fp;
	FILE *p;
	char *buf = NULL;
	int count, len, off;
	int sum = 0; // for debug
	int ret = -1;
	int i = 0;
	int badblocks = 0;
	unsigned char lzmaloader[4096];

	int brand = getRouterBrand();

	if (argc < 3) {
		fprintf(stderr, "usage: write [path] [device]\n");
		return -EINVAL;
	}
	const char *path = argv[1];
	const char *mtd = argv[2];
	int writeubi = 0;
	int writeubifs = 0;
	int writeubiformat = 0;
	/* 
	 * Netgear WGR614v8_L: Read, store and write back old lzma loader from 1st block 
	 */
	unsigned int trxhd = STORE32_LE(TRX_MAGIC);

	char *part;
	char *kernel = "0:HLOS";
	char *rootfs = "rootfs";
#if defined(HAVE_IPQ6018)
	switch (brand) {
	case ROUTER_LINKSYS_LN6001:
		part = getUEnv("boot_part");
		if (part) {
			dd_loginfoverbose("flash", "boot partition is %s", part);
//			if (!strcmp(part, "2")) {
//				kernel = "0:HLOS";
//				rootfs = "rootfs";
//			} else {
				kernel = "0:HLOS_1";
				rootfs = "rootfs_1";
//			}
			dd_loginfoverbose("flash", "flash to partition %s", kernel);
		} else {
			dd_logerror("flash", "no boot partition info found");
		}
		break;
	default:
		break;
	}
#endif
rewrite:;
	count = off = 0;
	nvram_seti("flash_active", 1);

#if defined(HAVE_MVEBU) || defined(HAVE_R9000) || defined(HAVE_IPQ806X) || defined(HAVE_R6800) || defined(HAVE_IPQ6018)
	#if defined(HAVE_R9000)
	int mtddev = getMTD("plex");
	#else
	int mtddev = getMTD("ddwrt");
	if (mtddev == -1) {
		mtddev = getMTD("jffs2");
	}
	#endif
	if (mtddev > 0) {
		char devdev[32];
		sprintf(devdev, "/dev/mtd%d", mtddev);
		eval("ubidetach", "-p", devdev, "-f");
	}
#endif

#if defined(HAVE_X86) || defined(HAVE_EROUTER) || defined(HAVE_VENICE)
	char disk[32];
	char *d = getdisc();
	eval("hdparm", "-W", "0", d);
	eval("sdparm", "-s", "WCE", "-S", d);
	eval("sdparm", "-c", "WCE", "-S", d);
	if (!strncmp(d, "mmcblk", 6))
		sprintf(disk, "/dev/%sp1", d);
	else if (!strncmp(d, "nvme", 4))
		sprintf(disk, "/dev/%sp1", d);
	else
		sprintf(disk, "/dev/%s1", d);

	/* open partitions from mmc device */
	char *kerneldisk = disk;
	if (!kerneldisk) {
		dd_logerror("flash", "partition for kernel not found");
		goto fail;
	}
	FILE *f_kernel = fopen(kerneldisk, "r+b");
	if (!f_kernel) {
		dd_logerror("flash", "Error opening: %s", kerneldisk);
		goto fail;
	}
	if (!strncmp(d, "mmcblk", 6))
		sprintf(disk, "/dev/%sp2", d);
	else if (!strncmp(d, "nvme", 4))
		sprintf(disk, "/dev/%sp2", d);
	else
		sprintf(disk, "/dev/%s2", d);

	char *rootfsdisk = disk;
	if (!rootfsdisk) {
		dd_logerror("flash", "partition for rootfs not found");
		goto fail;
	}
	FILE *f_rootfs = fopen(rootfsdisk, "r+b");
	if (!f_rootfs) {
		dd_logerror("flash", "Error opening: %s", rootfsdisk);
		goto fail;
	}
#else
	eval("hdparm", "-W", "0", "/dev/mmcblk0");
	eval("sdparm", "-s", "WCE", "-S", "/dev/mmcblk0");
	eval("sdparm", "-c", "WCE", "-S", "/dev/mmcblk0");

	/* open partitions from mmc device */
	char *kerneldisk = getgptpartitionbyname("/dev/mmcblk0", kernel);
	if (!kerneldisk) {
		dd_logerror("flash", "partition for kernel not found");
		goto fail;
	}
	FILE *f_kernel = fopen(kerneldisk, "r+b");
	if (!f_kernel) {
		dd_logerror("flash", "Error opening: %s", kerneldisk);
		goto fail;
	}

	char *rootfsdisk = getgptpartitionbyname("/dev/mmcblk0", rootfs);
	if (!rootfsdisk) {
		dd_logerror("flash", "partition for kernel not found");
		goto fail;
	}
	FILE *f_rootfs = fopen(rootfsdisk, "r+b");
	if (!f_rootfs) {
		dd_logerror("flash", "Error opening: %s", rootfsdisk);
		goto fail;
	}
#endif
	fseeko(f_kernel, 0, SEEK_END);
	off_t kernellen = ftello(f_kernel);
	rewind(f_kernel);

	fseeko(f_rootfs, 0, SEEK_END);
	off_t rootfslen = ftello(f_rootfs);
	rewind(f_rootfs);

	/* 
	 * Examine TRX/CHK header 
	 */

	if ((fp = fopen(path, "r"))) {
		count = safe_fread(&trx, 1, sizeof(struct trx_header), fp);
	} else {
		return -1;
	}
	trx.magic = STORE32_LE(trx.magic);
	trx.len = STORE32_LE(trx.len);
	trx.crc32 = STORE32_LE(trx.crc32);

	// count = http_get (path, (char *) &trx, sizeof (struct trx_header), 0);
	if (count < sizeof(struct trx_header)) {
		dd_logerror("%s: File is too small (%d bytes)", path, count);
		goto fail;
	}
	sysinfo(&info);
	if (trx.magic != TRX_MAGIC || trx.len < sizeof(struct trx_header)) {
		dd_logerror("flash", "%s: Bad trx header", path);
		goto fail;
	}

	if (STORE32_LE(trx.flag_version) & TRX_NO_HEADER)
		trx.len -= sizeof(struct trx_header);

	// #ifndef HAVE_WRK54G
	if (kernellen + rootfslen < trx.len) {
		dd_logerror("flash", "Image too big for partition: %s", mtd);
		perror(mtd);
		ret = -1;
		goto fail;
	}

	/* 
	 * See if we have enough memory to store the whole file 
	 */
	dd_loginfoverbose("flash", "freeram=[%ld] bufferram=[%ld]", info.freeram, info.bufferram);
	int mul = 1; // temporarily use 1 instead of 4 until we
#ifdef HAVE_IPQ6018
	#define MINEXTRA 64
#else
	#define MINEXTRA 8
#endif

	// found a a solution
	if (info.freeram >= (trx.len + MINEXTRA * 1024 * 1024) && brand != ROUTER_ASUS_AC58U) {
		dd_loginfoverbose("flash", "The free memory is enough, writing image once.");
		erase_info_length = trx.len;
	} else {
		erase_info_length = WRITE_BLOCKSIZE;
		dd_loginfoverbose("flash", "The free memory is not enough, writing image per %d bytes.", erase_info_length);
	}

	/* 
	 * Allocate temporary buffer 
	 */
	if (!(buf = malloc(erase_info_length))) {
		mul = 1;
		erase_info_length = WRITE_BLOCKSIZE;
		dd_loginfoverbose("flash", "The free memory is not enough, writing image per %d bytes.", erase_info_length);
		if (!(buf = malloc(erase_info_length))) {
			dd_logerror("flash", "memory allocation of %d bytes failed", erase_info_length);
			perror("malloc");
			goto fail;
		}
	}

	/* 
	 * Calculate CRC over header 
	 */
	crc = crc32((uint8 *)&trx.flag_version, sizeof(struct trx_header) - OFFSETOF(struct trx_header, flag_version),
		    CRC32_INIT_VALUE);
	crc_data = 0;
	int first = 0;
	/* 
	 * Write file or URL to MTD device 
	 */
	badblocks = 0;
	size_t ptr = 0;
	size_t pos = 0;
	FILE *f_write = f_kernel;
	unsigned long long f_kernellen = 0;
	unsigned long long f_rootfslen = 0;
	char kernelname[32];
	char rootfsname[32];
	for (erase_info_start = 0; erase_info_start < trx.len; erase_info_start += count) {
		len = MIN(erase_info_length, trx.len - erase_info_start);
		if ((STORE32_LE(trx.flag_version) & TRX_NO_HEADER) || erase_info_start)
			count = off = 0;
		else {
			count = off = sizeof(struct trx_header);
			memcpy(buf, &trx, sizeof(struct trx_header));
		}
		count += safe_fread(&buf[off], 1, len - off, fp);
		if (!ptr && !pos) {
			fwheader *header = (fwheader *)&buf[0];
			if (!nvram_match("DD_BOARD", header->devname)) {
				dd_logerror("flash", "image for \"%s\" is incompatible with device \"%s\"", header->devname,
					    nvram_safe_get("DD_BOARD"));
				goto fail;
			}
			memcpy(kernelname, header->partitions[0].name, 32);
			f_kernellen = le64_to_cpu(header->partitions[0].partsize);
			memcpy(rootfsname, header->partitions[1].name, 32);
			f_rootfslen = le64_to_cpu(header->partitions[1].partsize);

			if (f_kernellen > kernellen) {
				dd_logerror("flash", "Image of size %lld is too big for partition: %s", f_kernellen, kernelname);
				goto fail;
			}
			if (f_rootfslen > rootfslen) {
				dd_logerror("flash", "Image of size %lld is too big for partition: %s", f_rootfslen, rootfsname);
				goto fail;
			}
			dd_loginfoverbose("flash", "Flash %lld bytes to partition %s", f_kernellen, kernelname);
			ptr += sizeof(fwheader); // partcount, kernelname, kernelsize, rootfsname, rootfssize
		}

		/* 
		 * for debug 
		 */
		sum = sum + count;

		if (((count < len) && (len - off) > (WRITE_BLOCKSIZE)) || (count == 0 && feof(fp))) {
			dd_logerror("flash", "%s: Truncated file (actual %d expect %d)", path, count - off, len - off);
			goto fail;
		}
		/* 
		 * Update CRC 
		 */
		crc = crc32(&buf[off], count - off, crc);

		if (!squashfound) {
			for (i = 0; i < (count - off); i++) {
				unsigned int *sq = (unsigned int *)&buf[off + i];

				if (*sq == SQUASHFS_MAGIC) {
					squashfound = 1;
					break;
				}
				crc_data += (unsigned char)buf[off + i];
			}
			data_len += i;
		}
		/* 
		 * Check CRC before writing if possible 
		 */
		if (sum == trx.len) {
			if (crc != trx.crc32) {
				dd_logerror("flash", "%s: Bad CRC (0x%08X expected, but 0x%08X calculated)", path, trx.crc32, crc);
				goto fail;
			} else {
				dd_loginfoverbose("flash", "%s: CRC OK (0x%08X)", mtd, crc);
				dd_loginfoverbose("flash", "Writing image to flash, waiting a moment...");
			}
			printf("\n");
		}

		erase_info_length = WRITE_BLOCKSIZE;

		int length = ROUNDUP(count, WRITE_BLOCKSIZE);
		int base = erase_info_start;
		for (i = 0; i < (length / WRITE_BLOCKSIZE); i++) {
			int redo = 0;
again:;
			dd_loginfoverbose("flash", "write block [%d] at [0x%08X]", (base + (i * WRITE_BLOCKSIZE)),
					  base + (i * WRITE_BLOCKSIZE) + badblocks);
			erase_info_start = base + (i * WRITE_BLOCKSIZE);

			int l;
			for (l = 0; l < WRITE_BLOCKSIZE - ptr; l++) {
				unsigned char *p_buf = buf + (i * WRITE_BLOCKSIZE) + ptr + l;
				if (pos == f_kernellen) {
					dd_loginfoverbose("flash", "Flash %lld bytes to partition %s", f_rootfslen, rootfsname);
					f_write = f_rootfs;
				}
				pos++;
				putc(*p_buf, f_write);
			}
			ptr = 0;
		}
	}
	fsync(fileno(f_rootfs));
	fsync(fileno(f_kernel));
	sync();

	fseeko(f_rootfs, 0, SEEK_SET);
	fseeko(f_kernel, 0, SEEK_SET);
	dd_loginfoverbose("flash", "reread kernel partition");
	for (i = 0; i < kernellen; i++)
		getc(f_kernel);
	dd_loginfoverbose("flash", "reread rootfs partition");
	for (i = 0; i < rootfslen; i++)
		getc(f_rootfs);
	fclose(f_rootfs);
	fclose(f_kernel);

	dd_loginfoverbose("flash", "done [%d]", i * WRITE_BLOCKSIZE);
	/* 
	 * Netgear: Write len and checksum at the end of mtd1 
	 */
	int sector_start;
	char *tmp;

#if defined(HAVE_IPQ6018)
	switch (brand) {
	case ROUTER_LINKSYS_LN6001:
		part = getUEnv("boot_part");
		if (part) {
			dd_loginfoverbose("flash", "boot partition is %s", part);
//			if (!strcmp(part, "2")) {
//				eval("fw_setenv", "boot_part", "1");
//			} else {
//				eval("fw_setenv", "boot_part", "2");
//			}
		}

		break;
	default:
		break;
	}
#endif

	ret = 0;
	nvram_seti("flash_active", 0);
	if (buf) {
		free(buf);
	}

	if (fp)
		fclose(fp);
	return ret;

fail:
	nvram_seti("flash_active", 0);
	if (buf) {
		/* 
		 * Dummy read to ensure chip(s) are out of lock/suspend state 
		 */
		free(buf);
	}

	if (fp)
		fclose(fp);
	fclose(f_rootfs);
	fclose(f_kernel);
	return -1;
}

static int write_main(int argc, char *argv[])
{
	int mtd_fd = -1;
	struct mtd_info_user mtd_info;
	struct erase_info_user erase_info;
	struct erase_info_user tmp_erase_info;

	struct sysinfo info;
#ifdef HAVE_WRT160NL
	struct etrx_header etrx;
#endif
	struct trx_header trx;
	struct chk_header chk;
	unsigned int crc;
	int squashfound = 0;
	unsigned int crc_data = 0;
	unsigned int data_len = 0;
	unsigned int cal_chksum = 0;
	FILE *fp;
	FILE *p;
	char *buf = NULL;
	int count, len, off;
	int sum = 0; // for debug
	int ret = -1;
	int i = 0;
	int badblocks = 0;
	unsigned char lzmaloader[4096];
	int brand = getRouterBrand();

#if defined(HAVE_X86)
	return mmc_write_main(argc,argv);
#elif defined(HAVE_VENICE)
	return mmc_write_main(argc,argv);
#elif defined(HAVE_EROUTER)
	return mmc_write_main(argc,argv);
#elif defined(HAVE_IPQ95XX)
	switch (brand) {
	case ROUTER_8DEVICES_KIWI:
	case ROUTER_LINKSYS_LN6001:
		return mmc_write_main(argc,argv);
		break;
	}
		
#endif


	if (argc < 3) {
		fprintf(stderr, "usage: write [path] [device]\n");
		return -EINVAL;
	}
	const char *path = argv[1];
	const char *mtd = argv[2];
	int writeubi = 0;
	int writeubifs = 0;
	int writeubiformat = 0;
	/* 
	 * Netgear WGR614v8_L: Read, store and write back old lzma loader from 1st block 
	 */
	unsigned int trxhd = STORE32_LE(TRX_MAGIC);

	char *part;

#if defined(HAVE_MVEBU) || defined(HAVE_IPQ806X) || defined(HAVE_IPQ6018)
	switch (brand) {
	case ROUTER_WRT_1900AC:
	case ROUTER_WRT_1200AC:
	case ROUTER_WRT_1900ACV2:
	case ROUTER_WRT_1900ACS:
	case ROUTER_WRT_3200ACM:
	case ROUTER_WRT_32X:
	case ROUTER_LINKSYS_EA8500:
	case ROUTER_LINKSYS_EA8300:
	case ROUTER_LINKSYS_MR7350:
	case ROUTER_LINKSYS_MR7500:
	case ROUTER_LINKSYS_MX4200V1:
	case ROUTER_LINKSYS_MX4200V2:
	case ROUTER_LINKSYS_MX4300:
	case ROUTER_LINKSYS_MX8500:
	case ROUTER_LINKSYS_MX5300:
	case ROUTER_LINKSYS_MR5500:
	case ROUTER_LINKSYS_MX5500:
		part = getUEnv("boot_part");
		if (part) {
			dd_loginfoverbose("flash", "boot partition is %s", part);
			if (!strcmp(part, "2")) {
				mtd = "linux";
			} else {
				mtd = "linux2";
			}
			dd_loginfoverbose("flash", "flash to partition %s", mtd);
		} else {
			dd_logerror("flash", "no boot partition info found", mtd);
		}
		break;
	case ROUTER_DYNALINK_DLWRX36:
		writeubiformat = 1;
		mtd = "rootfs";
		eval("startservice", "finishupgrade", "-f");
		fprintf(stderr, "set fw env to mtdparts=mtdparts=nand0:0x6100000@0x1000000(fs),0x6100000@0x7a00000(fs_1)\n");
		eval("fw_setenv", "mtdparts", "mtdparts=nand0:0x6100000@0x1000000(fs),0x6100000@0x7a00000(fs_1)");
		break;
	case ROUTER_FORTINET_FAP231F:
		writeubiformat = 1;
		mtd = "rootfs";
		break;
	case ROUTER_GLINET_AX1800:
		writeubiformat = 1;
		mtd = "rootfs";
		break;
	case ROUTER_XIAOMI_BE7000:
		writeubiformat = 1;
		mtd = "rootfs";
		break;
	case ROUTER_BUFFALO_WXR5950AX12:
		writeubiformat = 1;
		mtd = "rootfs";
		break;
	}
#endif
rewrite:;
	count = off = 0;
	switch (brand) {
	case ROUTER_ASUS_AX89X:
		writeubifs = 1;
		break;
	case ROUTER_ASUS_AC58U:
		writeubi = 1;
		break;
	case ROUTER_TRENDNET_TEW827:
	case ROUTER_ASROCK_G10:
		if (nvram_matchi("bootpartition", 0)) {
			mtd = "linux2";
			eval("startservice", "bootsecondary", "-f");
		} else {
			eval("startservice", "bootprimary", "-f");
		}
		eval("startservice", "finishupgrade", "-f");
		break;
	case ROUTER_BUFFALO_WZR900DHP:
	case ROUTER_BUFFALO_WZR600DHP2:
	case ROUTER_LINKSYS_EA6900:
	case ROUTER_LINKSYS_EA6700:
	case ROUTER_LINKSYS_EA6350:
	case ROUTER_LINKSYS_EA6400:
	case ROUTER_LINKSYS_EA6500V2:
	case ROUTER_TRENDNET_TEW828:
		if (nvram_matchi("bootpartition", 1)) {
			mtd = "linux2";
			nvram_seti("bootpartition", 0);
			_nvram_commit();
		} else {
			mtd = "linux2";
			nvram_seti("bootpartition", 1);
			_nvram_commit();
		}
		break;
	case ROUTER_NETGEAR_WGR614L:
		if ((fp = fopen("/dev/mtdblock/1", "rb")))
			count = safe_fread(&trx, 1, sizeof(struct trx_header), fp);
		else
			return -1;

		memset(lzmaloader, 0, 4096);
		fseek(fp, trx.offsets[0], SEEK_SET);
		fread(lzmaloader, WGR614_LZMA_LOADER_SIZE, 1, fp);
		fclose(fp);
		break;
#ifdef HAVE_BCMMODERN
	case ROUTER_BELKIN_F7D3301:
	case ROUTER_BELKIN_F7D3302:
	case ROUTER_BELKIN_F7D4302:
	case ROUTER_BELKIN_F5D8235V3:

		if ((fp = fopen("/dev/mtdblock/1", "rb"))) {
			fread(&trxhd, 4, 1, fp);
			fclose(fp);
		}
		break;
#endif
	}
	nvram_seti("flash_active", 1);

	/* 
	 * Examine TRX/CHK header 
	 */
#ifdef HAVE_WRT160NL
	dd_loginfoverbose("flash", "size of ETRX header = %d", sizeof(struct etrx_header));
	if ((fp = fopen(path, "r"))) {
		count = safe_fread(&etrx, 1, sizeof(struct etrx_header), fp);
	} else
		return -1;
	memcpy(&trx, &etrx.trx, sizeof(struct trx_header));
	trx.magic = STORE32_LE(trx.magic);
	trx.len = STORE32_LE(trx.len);
	trx.crc32 = STORE32_LE(trx.crc32);

	trx.len += sizeof(struct code_header2);
#else

	if ((fp = fopen(path, "r"))) {
		count = safe_fread(&trx, 1, sizeof(struct trx_header), fp);

		if (trx.magic == NETGEAR_CHK_MAGIC) {
			dd_loginfoverbose("flash", "Netgear chk format detected");
			char board_id[18];
			char board_id2[19];
			safe_fread(&trx, 1, sizeof(struct chk_header) - sizeof(struct trx_header), fp);
			safe_fread(board_id, 1, sizeof(board_id), fp);
			memcpy(board_id2, board_id, 18);
			board_id2[18] = 0;
			int fail = 1;
			int c = 0;
			for (i = 0; i < (sizeof(netgear_ids) / sizeof(netgear_ids[0])); i++) {
				if (netgear_ids[i].id == brand) {
					if (!strncmp(board_id, netgear_ids[i].name, sizeof(board_id)))
						fail = 0;
					else
						c++;
					if (netgear_ids[i].name2 && !strncmp(board_id, netgear_ids[i].name2, sizeof(board_id)))
						fail = 0;
					else
						c++;
					if (netgear_ids[i].name3 && !strncmp(board_id, netgear_ids[i].name3, sizeof(board_id)))
						fail = 0;
					else
						c++;
					break;
				}
			}
			if (i == (sizeof(netgear_ids) / sizeof(netgear_ids[0]))) {
				dd_logerror("flash", "Error: Flash to OEM for board %s not supported yet", board_id2);
				return -1;
			}
			if (fail) {
				dd_logerror("flash", "Error: board id! but %s expected %s %s %s %s %s", board_id2,
					    c ? netgear_ids[i].name : "", c == 2 ? "and" : "or", c > 1 ? netgear_ids[i].name2 : "",
					    c > 2 ? " or " : "", c > 2 ? netgear_ids[i].name3 : "");
				return -1;
			}

			count = safe_fread(&trx, 1, sizeof(struct trx_header), fp);
		}

	} else {
		return -1;
	}
	trx.magic = STORE32_LE(trx.magic);
	trx.len = STORE32_LE(trx.len);
	trx.crc32 = STORE32_LE(trx.crc32);

#endif
	// count = http_get (path, (char *) &trx, sizeof (struct trx_header), 0);
	if (count < sizeof(struct trx_header)) {
		dd_logerror("%s: File is too small (%d bytes)", path, count);
		goto fail;
	}
	sysinfo(&info);
#ifndef HAVE_CAMBRIA
	#ifdef HAVE_SNMP
	stop_service("snmp");
	#endif
	#ifdef HAVE_PPPOESERVER
	stop_service("pppoeserver");
	#endif
	#ifdef HAVE_OLSRD
	stop_service("olsrd");
	#endif
	#ifdef HAVE_UPNP
	stop_service("upnpd");
	#endif
	#ifdef HAVE_FREERADIUS
	stop_service("freeradius");
	#endif
	#ifdef HAVE_TRANSMISSION
	stop_service("transmission");
	#endif
	#ifdef HAVE_PLEX
	stop_service("plex");
	#endif
	#ifdef HAVE_IPV6
	stop_service("radvd");
	#endif
	stop_service("resetbutton");
	stop_service("cron");
	stop_service("process_monitor");
	stop_service("wland");
	killall("wdswatchdog.sh", SIGTERM);
	killall("schedulerb.sh", SIGTERM);
	killall("proxywatchdog.sh", SIGTERM);
#endif
	eval("mount", "-f", "-o", "remount,ro", "/jffs");
	eval("umount", "-r", "-f", "/jffs");

#if defined(HAVE_MVEBU) || defined(HAVE_R9000) || defined(HAVE_IPQ806X) || defined(HAVE_R6800) || defined(HAVE_IPQ6018)
	#if defined(HAVE_R9000)
	int mtddev = getMTD("plex");
	#else
	int mtddev = getMTD("ddwrt");
	if (mtddev == -1) {
		mtddev = getMTD("jffs2");
	}
	#endif
	if (mtddev > 0) {
		char devdev[32];
		sprintf(devdev, "/dev/mtd%d", mtddev);
		eval("ubidetach", "-p", devdev, "-f");
	}
#endif
	if (trx.magic != TRX_MAGIC || trx.len < sizeof(struct trx_header)) {
		dd_logerror("flash", "%s: Bad trx header", path);
		goto fail;
	}
	/* 
	 * Open MTD device and get sector size 
	 */
	if ((mtd_fd = mtd_open(mtd, O_RDWR)) < 0 || ioctl(mtd_fd, MEMGETINFO, &mtd_info) != 0 ||
	    mtd_info.erasesize < sizeof(struct trx_header)) {
		perror(mtd);
		goto fail;
	}
	if (STORE32_LE(trx.flag_version) & TRX_NO_HEADER)
		trx.len -= sizeof(struct trx_header);

	// #ifndef HAVE_WRK54G
	if (mtd_info.size < trx.len) {
		dd_logerror("flash", "Image too big for partition: %s", mtd);
		perror(mtd);
		ret = -1;
		goto fail;
	}
	// #endif
	mtdtype = mtd_info.type;
	if (mtdtype == MTD_NANDFLASH)
		dd_loginfoverbose("flash", "Flash is NAND");

	/* 
	 * See if we have enough memory to store the whole file 
	 */
	dd_loginfoverbose("flash", "freeram=[%ld] bufferram=[%ld]", info.freeram, info.bufferram);
	int mul = 1; // temporarily use 1 instead of 4 until we
#ifdef HAVE_IPQ6018
	#define MINEXTRA 64
#else
	#define MINEXTRA 8
#endif

	// found a a solution
	if (info.freeram >= (trx.len + MINEXTRA * 1024 * 1024) && brand != ROUTER_ASUS_AC58U) {
		dd_loginfoverbose("flash", "The free memory is enough, writing image once.");
		/* 
		 * Begin to write image after all image be downloaded by web upgrade.
		 * In order to avoid upgrade fail if user unplug the ethernet cable
		 * during upgrading 
		 */
		// if(check_action() == ACT_WEBS_UPGRADE || check_action() ==
		// ACT_WEB_UPGRADE)
		erase_info.length = ROUNDUP(trx.len, mtd_info.erasesize);
	} else {
		erase_info.length = mtd_info.erasesize * mul;
		dd_loginfoverbose("flash", "The free memory is not enough, writing image per %d bytes.", erase_info.length);
	}
	if (writeubifs) {
		close(mtd_fd);
		mtd_fd = -1;
		char cmdline[64];
		sprintf(cmdline, "ubiupdatevol /dev/ubi0_3 - --size=%d", ROUNDUP(trx.len, mtd_info.erasesize));
		p = popen(cmdline, "wb");
	}

	if (writeubiformat) {
		close(mtd_fd);
		mtd_fd = -1;
		sysprintf("ubidetach -p /dev/mtd%d", getMTD(mtd));
		char cmdline[128];
		sprintf(cmdline, "ubiformat /dev/mtd%d -y -q -f - --image-size=%d", getMTD(mtd),
			ROUNDUP(trx.len, mtd_info.erasesize));
		p = popen(cmdline, "wb");
	}

	/* 
	 * Allocate temporary buffer 
	 */
	if (!(buf = malloc(erase_info.length))) {
		mul = 1;
		erase_info.length = mtd_info.erasesize * mul;
		dd_loginfoverbose("flash", "The free memory is not enough, writing image per %d bytes.", erase_info.length);
		if (!(buf = malloc(erase_info.length))) {
			dd_logerror("flash", "memory allocation of %d bytes failed", erase_info.length);
			perror("malloc");
			goto fail;
		}
	}

	/* 
	 * Calculate CRC over header 
	 */
	crc = crc32((uint8 *)&trx.flag_version, sizeof(struct trx_header) - OFFSETOF(struct trx_header, flag_version),
		    CRC32_INIT_VALUE);
	crc_data = 0;
#ifndef NETGEAR_CRC_FAKE
	calculate_checksum(0, NULL, 0); // init
#endif
	int first = 0;
	/* 
	 * Write file or URL to MTD device 
	 */
	badblocks = 0;
	for (erase_info.start = 0; erase_info.start < trx.len; erase_info.start += count) {
		len = MIN(erase_info.length, trx.len - erase_info.start);
		if ((STORE32_LE(trx.flag_version) & TRX_NO_HEADER) || erase_info.start)
			count = off = 0;
		else {
#ifdef HAVE_WRT160NL
			count = off = sizeof(struct etrx_header);
			memcpy(buf, &etrx, sizeof(struct etrx_header));
#else
			count = off = sizeof(struct trx_header);
			memcpy(buf, &trx, sizeof(struct trx_header));
#endif
		}
		// if (fp)
		count += safe_fread(&buf[off], 1, len - off, fp);
		// else
		// count +=
		// http_get (path, &buf[off], len - off, erase_info.start + off);

		/* 
		 * for debug 
		 */
		sum = sum + count;

		if (((count < len) && (len - off) > (mtd_info.erasesize * mul)) || (count == 0 && feof(fp))) {
			dd_logerror("flash", "%s: Truncated file (actual %d expect %d)", path, count - off, len - off);
			goto fail;
		}
		/* 
		 * Update CRC 
		 */
		crc = crc32(&buf[off], count - off, crc);
#ifndef NETGEAR_CRC_FAKE
		calculate_checksum(1, buf, count);
#endif

		if (!squashfound) {
			for (i = 0; i < (count - off); i++) {
				unsigned int *sq = (unsigned int *)&buf[off + i];

				if (*sq == SQUASHFS_MAGIC) {
					squashfound = 1;
					break;
				}
				crc_data += (unsigned char)buf[off + i];
			}
			data_len += i;
		}
		/* 
		 * Check CRC before writing if possible 
		 */
		if (sum == trx.len) {
			if (crc != trx.crc32) {
				dd_logerror("flash", "%s: Bad CRC (0x%08X expected, but 0x%08X calculated)", path, trx.crc32, crc);
				goto fail;
			} else {
				dd_loginfoverbose("flash", "%s: CRC OK (0x%08X)", mtd, crc);
				dd_loginfoverbose("flash", "Writing image to flash, waiting a moment...");
			}
			printf("\n");
		}
		if (!writeubi && !writeubifs && !writeubiformat) {
#if defined(HAVE_QCA4019) || defined(HAVE_IPQ6018)
			if (!first) {
				mtd_erase(mtd);
				first = 1;
			}
#else
			if (!first && mtdtype == MTD_NANDFLASH) {
				mtd_erase(mtd);
				first = 1;
			}
#endif
		}
		erase_info.length = mtd_info.erasesize;

		int length = ROUNDUP(count, mtd_info.erasesize);
		int base = erase_info.start;
		for (i = 0; i < (length / mtd_info.erasesize); i++) {
			int redo = 0;
again:;
			dd_loginfoverbose("flash", "write block [%d] at [0x%08X]", (base + (i * mtd_info.erasesize)),
					  base + (i * mtd_info.erasesize) + badblocks);
			if (!writeubifs && !writeubiformat) {
				erase_info.start = base + (i * mtd_info.erasesize);
				memcpy(&tmp_erase_info, &erase_info, sizeof(erase_info));
				tmp_erase_info.start += badblocks;
				if (tmp_erase_info.start >= mtd_info.size) {
					dd_logerror("flash", "Image too big for partition due too many bad flash blocks: %s", mtd);
					ret = -1;
					goto fail;
				}
				(void)ioctl(mtd_fd, MEMUNLOCK, &tmp_erase_info);
				if (mtd_block_is_bad(mtd_fd, tmp_erase_info.start)) {
					dd_loginfoverbose("flash", "\nSkipping bad block at 0x%08zx", erase_info.start);
					lseek(mtd_fd, mtd_info.erasesize, SEEK_CUR);
					badblocks += mtd_info.erasesize;
					goto again;
				}
				if (writeubi) {
					if (ioctl(mtd_fd, MEMERASE, &tmp_erase_info) != 0) {
						dd_logerror("flash", "\nerase/write failed");
						goto fail;
					}
				} else {
#if !defined(HAVE_QCA4019) && !defined(HAVE_IPQ6018)
					if (mtdtype != MTD_NANDFLASH) {
						if (ioctl(mtd_fd, MEMERASE, &tmp_erase_info) != 0) {
							dd_logerror("flash", "\nerase/write failed");
							goto fail;
						}
					}
#endif
				}
				if (write(mtd_fd, buf + (i * mtd_info.erasesize), mtd_info.erasesize) != mtd_info.erasesize) {
					dd_loginfoverbose("flash", "\nSkipping bad block at 0x%08zx", erase_info.start);
					lseek(mtd_fd, mtd_info.erasesize, SEEK_CUR);
					badblocks += mtd_info.erasesize;
					goto again;
				}
			} else {
				fwrite(buf + (i * mtd_info.erasesize), 1, mtd_info.erasesize, p);
			}
		}
	}
	if (writeubifs || writeubiformat)
		pclose(p);
	dd_loginfoverbose("flash", "\ndone [%d]", i * mtd_info.erasesize);
	/* 
	 * Netgear: Write len and checksum at the end of mtd1 
	 */
	int sector_start;
	char *tmp;
	if (brand == ROUTER_NETGEAR_WGR614L || brand == ROUTER_NETGEAR_WNR834B || brand == ROUTER_NETGEAR_WNR834BV2 ||
	    brand == ROUTER_NETGEAR_WNDR3300
	    //          || brand == ROUTER_NETGEAR_WNDR4000
	    || brand == ROUTER_NETGEAR_WNR3500L) {
#ifndef NETGEAR_CRC_FAKE
		cal_chksum = calculate_checksum(2, NULL, 0);
#endif
		char imageInfo[8];
		unsigned int cfe_size = CFE_SIZE_128K;
		unsigned int flash_len_chk_addr = NETGEAR_LEN_CHK_ADDR_4M;
		if (brand == ROUTER_NETGEAR_WNR3500L) {
			cfe_size = CFE_SIZE_256K;
			if (mtd_info.size > FLASH_SIZE_4M) {
				flash_len_chk_addr = NETGEAR_LEN_CHK_ADDR_8M;
			}
		}
/*
		if (brand == ROUTER_NETGEAR_WNDR4000) {
			cfe_size = CFE_SIZE_256K;
			flash_len_chk_addr = NETGEAR_LEN_CHK_ADDR_8M_2;
		}
*/
#ifndef NETGEAR_CRC_FAKE
		trx.len = STORE32_LE(trx.len);
		cal_chksum = STORE32_LE(cal_chksum);
#else
		trx.len = STORE32_LE(NETGEAR_CRC_FAKE_LEN);
		cal_chksum = STORE32_LE(NETGEAR_CRC_FAKE_CHK);
#endif
		memcpy(&imageInfo[0], (char *)&trx.len, 4);
		memcpy(&imageInfo[4], (char *)&cal_chksum, 4);
		sector_start = ((flash_len_chk_addr - cfe_size) / mtd_info.erasesize) * mtd_info.erasesize;
		if (lseek(mtd_fd, sector_start, SEEK_SET) < 0) {
			//fprintf( stderr, "Error seeking the file descriptor\n" );
			goto fail;
		}

		free(buf);
		if (!(buf = malloc(mtd_info.erasesize))) {
			//fprintf( stderr, "Error allocating image block\n");
			goto fail;
		}

		memset(buf, 0, mtd_info.erasesize);
		if (read(mtd_fd, buf, mtd_info.erasesize) != mtd_info.erasesize) {
			//fprintf( stderr, "Error reading last block from MTD device\n" );
			goto fail;
		}

		if (lseek(mtd_fd, sector_start, SEEK_SET) < 0) {
			//fprintf( stderr, "Error seeking the file descriptor\n" );
			goto fail;
		}

		erase_info.start = sector_start;
		erase_info.length = mtd_info.erasesize;
		ioctl(mtd_fd, MEMUNLOCK, &erase_info);
		if (ioctl(mtd_fd, MEMERASE, &erase_info) != 0) {
			//fprintf( stderr, "Error erasing MTD block\n" );
			goto fail;
		}

		tmp = buf + ((flash_len_chk_addr - cfe_size) % mtd_info.erasesize);
		memcpy(tmp, imageInfo, sizeof(imageInfo));
		if (write(mtd_fd, buf, mtd_info.erasesize) != mtd_info.erasesize) {
			//fprintf( stderr, "Error writing chksum to MTD device\n" );
			goto fail;
		}
		//fprintf( stderr, "TRX LEN = %x , CHECKSUM = %x\n", trx.len, cal_chksum );
#ifndef NETGEAR_CRC_FAKE
		dd_loginfoverbose("flash", "Write len/chksum @ 0x%X ...done.", flash_len_chk_addr);
#else
		dd_loginfoverbose("flash", "Write fake len/chksum @ 0x%X ...done.", flash_len_chk_addr);
#endif
	}

	/* Write old lzma loader */
	if (brand == ROUTER_NETGEAR_WGR614L) {
		int offset = trx.offsets[0];
		sector_start = (offset / mtd_info.erasesize) * mtd_info.erasesize;
		if (lseek(mtd_fd, sector_start, SEEK_SET) < 0) {
			//fprintf( stderr, "Error seeking the file descriptor\n" );
			goto fail;
		}

		free(buf);
		if (!(buf = malloc(mtd_info.erasesize))) {
			//fprintf( stderr, "Error allocating image block\n");
			goto fail;
		}

		memset(buf, 0, mtd_info.erasesize);
		if (read(mtd_fd, buf, mtd_info.erasesize) != mtd_info.erasesize) {
			//fprintf( stderr, "Error reading first block from MTD device\n" );
			goto fail;
		}

		if (lseek(mtd_fd, sector_start, SEEK_SET) < 0) {
			//fprintf( stderr, "Error seeking the file descriptor\n" );
			goto fail;
		}

		erase_info.start = sector_start;
		erase_info.length = mtd_info.erasesize;
		ioctl(mtd_fd, MEMUNLOCK, &erase_info);
		if (ioctl(mtd_fd, MEMERASE, &erase_info) != 0) {
			//fprintf( stderr, "Error erasing MTD block\n" );
			goto fail;
		}

		tmp = buf + (offset % mtd_info.erasesize);
		if (trx.offsets[1] - trx.offsets[0] >= WGR614_LZMA_LOADER_SIZE) {
			memcpy(tmp, lzmaloader,
			       trx.offsets[1] - trx.offsets[0]); //we asume lzma loader is shorter then gz loader
			//fprintf( stderr, "LZMA loader size OK, space=%d needed=%d\n", trx.offsets[1] - trx.offsets[0], WGR614_LZMA_LOADER_SIZE );
		} else {
			memset(buf, 0,
			       mtd_info.erasesize); //destroy 1st block, which puts router into tftp mode to allow recover
			//fprintf( stderr, "LZMA loader size too large, space=%d needed=%d\n", trx.offsets[1] - trx.offsets[0], WGR614_LZMA_LOADER_SIZE );
		}
		if (write(mtd_fd, buf, mtd_info.erasesize) != mtd_info.erasesize) {
			//fprintf( stderr, "Error writing LZMA loader to MTD device\n" );
			goto fail;
		}

		dd_loginfoverbose("flash", "Write lzma loader...done.");
	} // end

#ifdef HAVE_BCMMODERN
	/* Write Belkin magic */
	if (brand == ROUTER_BELKIN_F7D3301 || brand == ROUTER_BELKIN_F7D3302 || brand == ROUTER_BELKIN_F7D4302 ||
	    brand == ROUTER_BELKIN_F5D8235V3) {
		sector_start = 0;
		unsigned int be_magic = STORE32_LE(trxhd);
		char be_trx[4];
		memcpy(&be_trx[0], (char *)&be_magic, 4);
		if (lseek(mtd_fd, sector_start, SEEK_SET) < 0) {
			//fprintf( stderr, "Error seeking the file descriptor\n" );
			goto fail;
		}

		free(buf);
		if (!(buf = malloc(mtd_info.erasesize))) {
			//fprintf( stderr, "Error allocating image block\n");
			goto fail;
		}

		memset(buf, 0, mtd_info.erasesize);
		if (read(mtd_fd, buf, mtd_info.erasesize) != mtd_info.erasesize) {
			//fprintf( stderr, "Error reading first block from MTD device\n" );
			goto fail;
		}

		if (lseek(mtd_fd, sector_start, SEEK_SET) < 0) {
			//fprintf( stderr, "Error seeking the file descriptor\n" );
			goto fail;
		}

		erase_info.start = sector_start;
		erase_info.length = mtd_info.erasesize;
		ioctl(mtd_fd, MEMUNLOCK, &erase_info);
		if (ioctl(mtd_fd, MEMERASE, &erase_info) != 0) {
			//fprintf( stderr, "Error erasing MTD block\n" );
			goto fail;
		}

		memcpy(buf, be_trx, 4);
		if (write(mtd_fd, buf, mtd_info.erasesize) != mtd_info.erasesize) {
			//fprintf( stderr, "Error writing Belkin magic to MTD device\n" );
			goto fail;
		}

		dd_loginfoverbose("flash", "Write Belkin magic...done.");
	} // end
#endif
#if defined(HAVE_MVEBU) || defined(HAVE_IPQ806X) || defined(HAVE_IPQ6018)
	switch (brand) {
	case ROUTER_LINKSYS_EA8500:
	case ROUTER_LINKSYS_MR7350:
	case ROUTER_LINKSYS_MR7500:
	case ROUTER_LINKSYS_MX4200V1:
	case ROUTER_LINKSYS_MX4200V2:
	case ROUTER_LINKSYS_MX4300:
	case ROUTER_LINKSYS_MX8500:
	case ROUTER_LINKSYS_MX5300:
	case ROUTER_LINKSYS_MR5500:
	case ROUTER_LINKSYS_MX5500:
		part = getUEnv("boot_part");
		if (part) {
			dd_loginfoverbose("flash", "boot partition is %s", part);
			if (!strcmp(part, "2")) {
				eval("fw_setenv", "boot_part", "1");
			} else {
				eval("fw_setenv", "boot_part", "2");
			}
		}

		break;
	case ROUTER_WRT_1900AC:
	case ROUTER_WRT_1200AC:
	case ROUTER_WRT_1900ACV2:
	case ROUTER_WRT_1900ACS:
	case ROUTER_WRT_3200ACM:
	case ROUTER_WRT_32X:
	case ROUTER_LINKSYS_EA8300:
		part = getUEnv("boot_part");
		if (part) {
			dd_loginfoverbose("flash", "boot partition is %s", part);
			if (!strcmp(part, "2")) {
				eval("ubootenv", "set", "boot_part", "1");
			} else {
				eval("ubootenv", "set", "boot_part", "2");
			}
		}
		break;
	}
#endif

	ret = 0;
	nvram_seti("flash_active", 0);
	if (buf) {
		/* 
		 * Dummy read to ensure chip(s) are out of lock/suspend state 
		 */
		if (mtd_fd >= 0)
			(void)read(mtd_fd, buf, 2);
		free(buf);
	}

	if (mtd_fd >= 0)
		close(mtd_fd);
	if (fp)
		fclose(fp);
#ifdef HAVE_CA8
	#ifndef HAVE_ALPHA
		#ifndef HAVE_USR5453
	buf = malloc(65536);
	FILE *in = fopen("/dev/mtdblock/2", "rb");
	fread(buf, 65536, 1, in);
	fclose(in);
	struct img_info *image_info;
	image_info = buf + 0x56;
	image_info->lenght = data_len;
	image_info->CRC = crc_data;
	in = fopen("/tmp/bdata", "wb");
	fwrite(buf, 65536, 1, in);
	fclose(in);
	dd_loginfoverbose("flash", "fixup CRC %X and LEN %X", crc_data, data_len);
	eval("mtd", "-f", "write", "/tmp/bdata", "bdata");
		#endif
	#endif
#endif
#ifdef HAVE_WZRHPAG300NH
	// must delete checksum, otherwise device will not boot anymore. the checksum gets recreated by the bootloader
	sysprintf("ubootenv del buf_crc");
#endif
	switch (brand) {
	case ROUTER_BUFFALO_WXR1900DHP:
		// now fuck myself up
		if (!strncmp(path, "/dev",
			     4)) // break here, if we already called ourself
			break;
		sysprintf("write /dev/mtdblock3 linux2"); //fixup for wxr1900 cfe
		break;
	}
	return ret;

fail:
	nvram_seti("flash_active", 0);
	if (buf) {
		/* 
		 * Dummy read to ensure chip(s) are out of lock/suspend state 
		 */
		if (mtd_fd >= 0)
			(void)read(mtd_fd, buf, 2);
		free(buf);
	}

	if (mtd_fd >= 0)
		close(mtd_fd);
	if (fp)
		fclose(fp);
	return -1;
}

/* 
 * Irving -  We need an unlock function in order to mount a r/w jffs2 partition
 * Unlock an MTD device
 * @param       mtd     path to or partition name of MTD device
 * @return      0 on success and errno on failure
 */
static int mtd_unlock(const char *mtd)
{
	int mtd_fd;
	struct mtd_info_user mtd_info;
	struct erase_info_user lock_info;
	/* 
	 * Open MTD device 
	 */
	if ((mtd_fd = mtd_open(mtd, O_RDWR)) < 0) {
		perror(mtd);
		return errno;
	}

	/* 
	 * Get sector size 
	 */
	if (ioctl(mtd_fd, MEMGETINFO, &mtd_info) != 0) {
		perror(mtd);
		close(mtd_fd);
		return errno;
	}

	lock_info.start = 0;
	lock_info.length = mtd_info.size;
	if (ioctl(mtd_fd, MEMUNLOCK, &lock_info)) {
		dd_logerror("flash", "Could not unlock MTD device: %s", mtd);
		perror(mtd);
		close(mtd_fd);
		return errno;
	}

	close(mtd_fd);
	return 0;
}

#ifndef NETGEAR_CRC_FAKE
// Netgear image checksum
static unsigned int calculate_checksum(int action, char *s, int size)
{
	static unsigned int c0, c1;
	unsigned int checksum, b;
	int i;
	switch (action) {
	case 0:
		c0 = c1 = 0;
		break;
	case 1:
		for (i = 0; i < size; i++) {
			c0 += s[i] & 0xff;
			c1 += c0;
		}
		break;
	case 2:
		b = (c0 & 65535) + ((c0 >> 16) & 65535);
		c0 = ((b >> 16) + b) & 65535;
		b = (c1 & 65535) + ((c1 >> 16) & 65535);
		c1 = ((b >> 16) + b) & 65535;
		checksum = ((c1 << 16) | c0);
		return checksum;
	}
	return 0;
}
#endif
