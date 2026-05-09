#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#include "mcr.h"

static uint8_t flash[128*1024];
static unsigned char data[128*1025];

int main(int argc, char *argv[])
{
	printf("MemoryCard BIN TO MCR - by Orion_ [2013] / mcrtool\n\n");

	if (argc != 4) {
		printf("Usage: bin2mcr FileID file.bin file.mcr\n\n");
		printf("FileID Description: BcSlCTxCCCCCFILENAME (20 char max)\n");
		printf("                    Bc -> BI = Japan, BA = America, BE = Europe\n");
		printf("                      Sl -> SC = Sony Computer, SL = Sony Licensed\n");
		printf("                        C -> P = Japan, U = America, E = Europe\n");
		printf("                         T -> S = Game, D = Demo, M = ?\n");
		printf("                          x -> - = Normal Save, P = PocketStation\n");
		printf("                           CCCCC -> Game Digit Code\n");
		printf("                                FILENAME -> This Save Specific Filename\n");
		printf("\nFileID Example:\n");
		printf("BISLPS-00000GAMENAME Sony Licensed Japan,   Game Code:00000 Filename: GAMENAME\n");
		printf("BASCUS-21042SAVEFILE Sony Computer America, Game Code:21042 Filename: SAVEFILE\n");
		printf("BESCES-88888FILENAME Sony Computer Europe,  Game Code:88888 Filename: FILENAME\n");
		printf("BESLESP00000MINIGAME Sony Licensed Europe,  PocketStation   Filename: MINIGAME\n");
		return 1;
	}

	/* --- Read .bin file --- */
	FILE *f = fopen(argv[2], "rb");
	if (!f) {
		printf("Cannot open input file\n");
		return 1;
	}

	memset(data, 0, sizeof(data));
	int size = fread(&data[128], 1, sizeof(data) - 128, f);
	fclose(f);

	if ((data[128] != 'S') || (data[129] != 'C')) {
		printf("Bad MemoryCard BIN file format\n");
		return 1;
	}

	/* --- Build MCS header in data[0..127] (same as bin2mcs) --- */
	size = (size + 8191) >> 13;	/* One Block = 8k */
	data[128 + 3] = size;		/* Adjust Block Number */
	size <<= 13;			/* Pad to 8k */

	data[0] = 0x51;
	data[4] = (size >>  0) & 0xFF;
	data[5] = (size >>  8) & 0xFF;
	data[6] = (size >> 16) & 0xFF;
	data[7] = (size >> 24) & 0xFF;
	data[8] = 1;	/* next block */
	strncpy((char *)&data[10], argv[1], 20);

	int i;
	for (i = 0; i < 127; i++)
		data[127] ^= data[i];

	/* --- Initialize blank MCR (superblock) --- */
	memcpy(flash, mcr_superblock, 0x2000);

	/* --- Write directory entry for slot 0 --- */
	memcpy(flash + 0x80, data, 128);

	/* --- Copy binary data into data area --- */
	memcpy(flash + 0x2000, &data[128], size);

	/* --- Fill continuation directory entries for multi-block saves --- */
	int block = (size + 8191) / 8192;
	for (i = 1; i < block; i++) {
		uint8_t *p = flash + 0x80 + i * 0x80;

		p[0] = 0x52;
		p[127] = 0;
		p[8] = i + 1;
		p[9] = 0;

		if (i == block - 1) {
			p[0] = 0x53;
			p[8] = 0xFF;
			p[9] = 0xFF;
		}

		int j;
		for (j = 0; j < 127; j++) p[127] ^= p[j];
	}

	/* --- Write MCR file --- */
	FILE *mcr = fopen(argv[3], "wb");
	if (!mcr) {
		printf("Cannot create output file\n");
		return 1;
	}

	fwrite(flash, 128 * 1024, 1, mcr);
	fclose(mcr);

	printf("Done: %s -> %s (%d block(s))\n", argv[2], argv[3], block);
	return 0;
}
