#include <stdio.h>
#include <complex.h> //c standard library is the goat
#include <stdint.h>
#include <math.h>

#include "stpdbmp.h"

#define imin(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
	int r;
	int g;
	int b;
} Color;

int width = 800;
int height = 800;
int maxIterations = 100;
double escapeRadius = 2;
//-0.79 + 0.15 * I;
//0.28 + 0.008 * I;
//-0.391 - 0.587 * I;
//-0.75 + 0.11 * I;
double complex c = -0.75 + 0.11 * I;
double scale = 1.75;
double complex offset = 0 + 0 * I;

uint8_t red(int i) {
	return sin(((double)i)/1.1 + 0) * 127 + 128;
}

uint8_t green(int i) {
	return sin(((double)i)/1.1 + 2) * 127 + 128;
}

uint8_t blue(int i) {
	return sin(((double)i)/1.1 + 4) * 127 + 128;
}

int main(int agc, char** argv) {
	BMP* bmp = allocateBMP(width, height, "out.bmp");
	
	for(int y = 0; y < height; y++) {
		for(int x = 0; x < width; x++) {
			double complex z = offset + scale * ((double)y / ((double)width / 2) - 1) + scale *  ((double)x / ((double)height / 2) - 1) * I;
			int i = 0;
			while(i < maxIterations) {
				if(cabs(z) > escapeRadius) {
					break;
				}
				z = z * z + c;
				i++;
			}
			if(i == maxIterations) {
				bmp->pixels[(x + y * width) * 3 + 0] = 0;
				bmp->pixels[(x + y * width) * 3 + 1] = 0;
				bmp->pixels[(x + y * width) * 3 + 2] = 0;
			} else {
				bmp->pixels[(x + y * width) * 3 + 0] = red(i);
				bmp->pixels[(x + y * width) * 3 + 1] = green(i);
				bmp->pixels[(x + y * width) * 3 + 2] = blue(i);
			}

		}
	}	

	saveBMP(bmp);
	free(bmp);
	return 0;
}
