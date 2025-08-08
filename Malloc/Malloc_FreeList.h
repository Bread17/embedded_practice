#pragma once
#ifndef MALLOC_FREELIST_H_H
#define MALLOC_FREELIST_H_H

#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif //__cplusplus
	// Initialize malloc with a memory address and Pool Size
	void malloc_blockInit(void* pAddr, size_t size);
	// Free-list malloc implementaion
	void* block_malloc(size_t size);
	// Corresponding free-list free implementation
	void block_free(void* ptr);
#ifdef __cplusplus
}
#endif //__cplusplus

#endif //MALLOC_FREELIST_H_H