#include <stdint.h>
#include "LinkedList.h"
#include "Malloc_FreeList.h"

#ifndef ALIGN
#define ALIGN(num, align) (((num) + ((align) - 1)) & ~((align) - 1))
#endif

typedef struct
{
	ll_t node;
	size_t size;
	uint8_t* block;
}Malloc_Chunk_t;

#define ALLOC_HEADER_SZ offsetof(Malloc_Chunk_t, block)

// enforcing the minimum allocation size is 32B
#define MIN_ALLOC_SZ (ALLOC_HEADER_SZ + 32)

//Initialize the internal linked list
static LIST_INIT(free_list);

/** Private Function*/
void defrag_free_list(void)
{
	Malloc_Chunk_t* pBlk, *pPrevBlk = NULL, *pTemp;

	list_for_each_entry_safe(pBlk, Malloc_Chunk_t, pTemp, &free_list, node)
	{
		if (pPrevBlk)
		{
			if ((((uintptr_t)&pPrevBlk->block) + pPrevBlk->size) == (uintptr_t)pBlk)
			{
				pPrevBlk->size += ALLOC_HEADER_SZ + pBlk->size;
				list_del(&pBlk->node);
			}
		}
		pPrevBlk = pBlk;
	}
}
/**Public API*/

void malloc_blockInit(void* pAddr, size_t size)
{
	Malloc_Chunk_t* pBlk;
	// aligned the start address of our block to next pointer aligned number
	pBlk = (Malloc_Chunk_t*)ALIGN((uintptr_t)pAddr, sizeof(void*));

	// calculate the actual size - remove alignment and header space
	pBlk->size = (uintptr_t)pAddr + size - (uintptr_t)pBlk - ALLOC_HEADER_SZ;

	list_add(&pBlk->node, &free_list);
}

void* block_malloc(size_t size)
{
	void* ptr = NULL;
	Malloc_Chunk_t*pBlk = NULL;
	if (size > 0)
	{
		size = ALIGN(size, sizeof(void*));

		// try to find a big enough block to alloc
		list_for_each_entry(pBlk, Malloc_Chunk_t ,&free_list, node)
		{
			if (pBlk->size >= size)
			{
				ptr = &pBlk->block;
				break;
			}
		}
	}
	// we found something
	if (ptr)
	{
		// Try to split the block
		if ((pBlk->size - size) >= MIN_ALLOC_SZ)
		{
			Malloc_Chunk_t* pNewblk;
			pNewblk = (Malloc_Chunk_t*)((uintptr_t)(&pBlk->block) + size);
			pNewblk->size = pBlk->size - size - ALLOC_HEADER_SZ;
			pBlk->size = size;
			_List_add(&pNewblk->node, &pBlk->node, pBlk->node.next);
		}
		list_del(&pBlk->node);
	}

	return ptr;
}

void block_free(void* ptr)
{
	Malloc_Chunk_t* pBlk, *pFreeBlk;

	// Check the Pointer is not NULL
	if (ptr)
	{
		// Get the corresponding alloc block
		pBlk = container_of(ptr, Malloc_Chunk_t, block);

		// Put back the block to the proper location
		list_for_each_entry(pFreeBlk, Malloc_Chunk_t ,&free_list, node)
		{
			if (pFreeBlk > pBlk)
			{
				_List_add(&pBlk->node, pFreeBlk->node.prev, &pFreeBlk->node);
				goto blockadddone;
			}
		}
		list_add_tail(&pBlk->node, &free_list);

	blockadddone:
		// Try to combined memory
		defrag_free_list();
	}
}
