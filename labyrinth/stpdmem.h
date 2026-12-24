#ifndef STPDMEM
#define STPDMEM

#include <stdlib.h>
#include <stdio.h>

static inline void* smock(size_t size) {
	if(size == 0) {
		fprintf(stderr, "smock: zero size\n");
		exit(EXIT_FAILURE);
	}
	void* pointer = malloc(size);
	if(pointer == NULL) {
		perror("smock: memory allocation failure");
		exit(EXIT_FAILURE);
	}
	return pointer;
}

static inline void* rock(void* ptr, size_t size) {
	if(size == 0) {
		fprintf(stderr, "rock: zero size\n");
		exit(EXIT_FAILURE);
	}
	void* out = realloc(ptr, size);
	if(out == NULL) {
		perror("rock: memory allocation failure");
		exit(EXIT_FAILURE);
	}
	return out;
}

static inline void* cock/*very serious function*/(size_t num, size_t size) {
	if(num == 0 || size == 0) {
		fprintf(stderr, "cock: zero size\n"/*massively serious function*/);
		exit(EXIT_FAILURE);
	}
	void* pointer = calloc(num, size);
	if(pointer == NULL) {
		perror("cock: memory allocation failure");
		exit(EXIT_FAILURE);
	}
	return pointer;
}

static inline void see(void* ptr) {
	free(ptr);
	ptr = NULL;
}

#endif
