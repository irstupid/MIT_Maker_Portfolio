#ifndef STPDBMP
#define STPDBMP

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stpdmem.h>

typedef struct {
	uint8_t* pixels; // R1 G1 B1 R2 G2 B2 R3 G3 B3...
	int width;
	int height;
	char* name;
} BMP;

static inline BMP* allocateBMP(int width, int height, char* name) {
	int namePadding = (8 - (strlen(name) + 1) % 8) % 8; //i hate padding
	BMP* out = smock(sizeof(BMP) +
	                 strlen(name) + 1 + namePadding +
	                 width * height * 3);
	out->width = width;
	out->height = height;
	out->name = (char*)(out + 1);
	strcpy(out->name, name);
	out->pixels = (uint8_t*)(out->name + strlen(name) + 1 + namePadding);
	return out;
}

static inline void saveBMP(BMP* bmp) {
	FILE *file = fopen(bmp->name, "wb");
	if(file == NULL) {
		perror("failed to open file");
		return;
	}
	
	int width = bmp->width;
	int height = bmp->height;
	int padding = (4 - (width * 3) % 4) % 4;
	int imageSize = (width * 3 + padding) * height;
	
	#define FW(a) fputc((a), file);
	uint32_t data;
	#define WV(a) \
	data = (uint32_t)(a);\
	fwrite(&data, sizeof(uint32_t), 1, file);
	
	FW(0x42) FW(0x4D) //"BM" header
	WV(imageSize + 54) //total file size
	FW(0x00) FW(0x00) FW(0x00) FW(0x00) //idk
	FW(0x36) FW(0x00) FW(0x00) FW(0x00) //idk
	FW(0x28) FW(0x00) FW(0x00) FW(0x00) //idk
	WV(width)
	WV(height)
	FW(0x01) FW(0x00) FW(0x18) FW(0x00) //3 bytes per pixel (rgb)
	FW(0x00) FW(0x00) FW(0x00) FW(0x00) //idk
	WV(imageSize)
	FW(0xC4) FW(0x0E) FW(0x00) FW(0x00) //print resolution stuff
	FW(0xC4) FW(0x0E) FW(0x00) FW(0x00) //dosent really matter (usually ignored)
	FW(0x00) FW(0x00) FW(0x00) FW(0x00) FW(0x00) FW(0x00) FW(0x00) FW(0x00)

	//start of image data from bottom left to top right
	for(int y = height - 1; y >= 0; y--) {
		for(int x = 0; x < width; x++) {
			//blue green red
			fputc(bmp->pixels[(x + y * width) * 3 + 2], file);
			fputc(bmp->pixels[(x + y * width) * 3 + 1], file);
			fputc(bmp->pixels[(x + y * width) * 3 + 0], file);
		}
		//add padding
		unsigned char zero = 0; //i hate this why cant i just use the ro pointer
		fwrite(&zero, 1, padding, file);
	}
	
	fclose(file);
	#undef FW
	#undef WV
}

#endif
