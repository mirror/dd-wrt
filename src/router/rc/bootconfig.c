/*
 * bootconfig.c
 *
 * Copyright (C) 2026 Sebastian Gottschall <s.gottschall@dd-wrt.com>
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

#include <stdio.h>
#include <stdlib.h>

#define ALT_PART_NAME_LENGTH 16
#define NUM_ALT_PARTITION 16
struct per_part_info {
	char name[ALT_PART_NAME_LENGTH];
	unsigned int primaryboot; // for 0:HLOS and 0:rootfs this must be set to 1 to boot from secondary 0:HLOS_1 partition
};

typedef struct {
#define _SMEM_DUAL_BOOTINFO_MAGIC_START 0xA3A2A1A0
#define _SMEM_DUAL_BOOTINFO_MAGIC_START_TRYMODE 0xA3A2A1A1
#define _SMEM_DUAL_BOOTINFO_MAGIC_END 0xB3B2B1B0

	/* Magic number for identification when reading from flash */
	unsigned int magic_start;
	/* upgradeinprogress indicates to attempting the upgrade */
	unsigned int age;
	/* numaltpart indicate number of alt partitions */
	unsigned int numaltpart;

	struct per_part_info per_part_entry[NUM_ALT_PARTITION];

	unsigned int magic_end;

} qca_smem_bootconfig_info_t;

int main(int argc, char *argv[])
{
	qca_smem_bootconfig_info_t info;
	FILE *fp;
	if (argc < 2) {
		fprintf(stderr, "you need to specify a bootconfig partition\n");
		fprintf(stderr, "syntax:\n");
		fprintf(stderr, "bootconfig partitionpath [bootindex]\n");
		exit(-1);
	}

	fp = fopen(argv[1], "rb");
	fread(&info, sizeof(info), 1, fp);
	fclose(fp);

	if (info.magic_start != _SMEM_DUAL_BOOTINFO_MAGIC_START || info.magic_end != _SMEM_DUAL_BOOTINFO_MAGIC_END) {
		fprintf(stderr, "invalid magic. not a bootinfo partition\n");
		exit(-2);
	}
	fprintf(stdout, "magic_start :%08X\n", info.magic_start);
	fprintf(stdout, "magic_end   :%08X\n", info.magic_end);
	fprintf(stdout, "age         :%d\n", info.age);
	fprintf(stdout, "numaltpart  :%d\n", info.numaltpart);
	int i;
	for (i = 0; i < info.numaltpart; i++) {
		fprintf(stdout, "partition %d\tname\t%16s primaryboot %d\n", i, info.per_part_entry[i].name,
			info.per_part_entry[i].primaryboot);
	}

	if (argc == 3) {
		info.age++;
		for (i = 0; i < info.numaltpart; i++) {
			if (!strcmp(info.per_part_entry[i].name, "0:HLOS") || !strcmp(info.per_part_entry[i].name, "rootfs")) {
				fprintf(stderr, "switch %s to %d\n", info.per_part_entry[i].name, atoi(argv[2]) ? 1 : 0);
				info.per_part_entry[i].primaryboot = atoi(argv[2]) ? 1 : 0;
			}
		}
		fprintf(stdout, "write new config\n");
		fp = fopen(argv[1], "wb");
		fwrite(&info, sizeof(info), 1, fp);
		fclose(fp);
	}
}