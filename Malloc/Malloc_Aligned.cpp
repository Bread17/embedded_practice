#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "Memory.h"

//This implementation is using malloc to build aligned malloc

#ifndef MYALIGN
#define MYALIGN(num, align) (((num) + (align - 1)) & ~((align) - 1))
#endif

#define MYMEMALIGN(align, size) aligned_malloc(align, size)

typedef uint16_t offset_t;
#define PTR_OFFSET_SZ sizeof(offset_t)

/** API*/
void* aligned_malloc(size_t align, size_t size)
{
	void* ptr = NULL;
	// check align is power to 2
	assert((align & (align - 1)) == 0);
	if (align && size)
	{
		size_t hdr_size = PTR_OFFSET_SZ + (align - 1);
		void* p = malloc(size + hdr_size);
		if (p)
		{
			// align the resulting value to the argumeter alignment
			ptr = (void*)MYALIGN(((uintptr_t)p + PTR_OFFSET_SZ), align);

			// Calculate the offset and store to aligned pointer
			*((offset_t*)ptr - 1) = (offset_t)((uintptr_t)ptr - (uintptr_t)p);
		}
	}

	return ptr;
}
void aligned_free(void* ptr)
{
	assert(ptr);

	// get the offset
	offset_t offset = *((offset_t*)ptr - 1);

	// get original pointer
	void* p = (void*)((uint8_t *)ptr - offset);

	free(p);
}