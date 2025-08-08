#include "gtest/gtest.h"

#include "Memory.h"
#include "Malloc_FreeList.h"
#include <stdio.h>

#define MALLOC_SIZE (4 * 1024 * 1024)

class MallocAlignedTests : public ::testing::Test {
protected:

    /// 
    void SetUp() override {
		my_block = malloc(MALLOC_SIZE);
    }

    /// Tears down the allocator.
    void TearDown() override {
		free(my_block);
		my_block = nullptr;
    }
protected:
	void* my_block;
};

TEST_F(MallocAlignedTests, MemoryAlignedTests)
{
	void* x = aligned_malloc(8, 100);
	void* y = aligned_malloc(32, 1035);
	void* z = aligned_malloc(4, 8);

	printf("\tNote: you may see 4-8 byte alignment on host PC\n");
	printf("aligned to 8: %p\n", x);
	printf("aligned to 32: %p\n", y);
	printf("aligned to 4: %p\n", z);

	aligned_free(x), x = NULL;
	aligned_free(y), y = NULL;
	aligned_free(z), z = NULL;
}

TEST_F(MallocAlignedTests, MemoryFreeListTests)
{
	malloc_blockInit(my_block, MALLOC_SIZE);
	void* t1 = block_malloc(100);
	printf("Malloc'd from free list: %p\n", t1);

	void* t2 = block_malloc(4 * 1024);
	printf("Malloc'd from free list: %p\n", t2);

	printf("Putting first pointer back into the pool\n");
	block_free(t1), t1 = NULL;

	printf("Alloc'ing same size as first pointer\n");
	t1 = block_malloc(100);

	printf("Malloc'd from free list: %p\n", t1);

	block_free(t2), t2 = NULL;
	block_free(t1), t1 = NULL;
}