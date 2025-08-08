#include <stdlib.h>
#include <assert.h>

#include "Circular_Buffer.h"

// This implementation is threadsafe for a single producer and single consumer
// Wasteh a slot in the buffer
// Full state is head + 1 == tail
// Empty state is head == tail
// The definition of Circular Buffer structure

struct circular_buffer_t
{
	uint8_t		*pBuffer;
	size_t		Head;
	size_t		Tail;
	size_t		BufferMaxSize;
};

/**Private Function -*/

static inline size_t advance_headtail_value(size_t value, size_t max)
{
	if (++value == max) value = 0;

	return value;
}

/**APIs -*/

Cbuf_handle Circular_Buffer_Init(uint8_t* pBuf, size_t size)
{
	assert(pBuf && size > 1);

	// Allocate new Circular Buffer Container
	Cbuf_handle CBuf = (Cbuf_handle)malloc(sizeof(circular_buffer_t));

	assert(CBuf);

	CBuf->pBuffer = pBuf;
	CBuf->BufferMaxSize = size;
	Circular_Buffer_Reset(CBuf);

	assert(Circular_Buffer_Empty(CBuf));

	return CBuf;
}

void Circular_Buffer_Free(Cbuf_handle handle)
{
	assert(handle);
	free(handle);
}

void Circular_Buffer_Reset(Cbuf_handle handle)
{
	assert(handle);
	handle->Head = 0;
	handle->Tail = 0;
}

/// For thread safety, do not use put - use try_put.
void Circular_Buffer_Put(Cbuf_handle handle, uint8_t data)
{
	assert(handle && handle->pBuffer);
	handle->pBuffer[handle->Head] = data;

	if (Circular_Buffer_Full(handle))
	{
		handle->Tail = advance_headtail_value(handle->Tail, handle->BufferMaxSize);
	}
	handle->Head = advance_headtail_value(handle->Head, handle->BufferMaxSize);

}

int Circular_Buffer_Try_Put(Cbuf_handle handle, uint8_t data)
{
	int result = -1;
	assert(handle && handle->pBuffer);
	if (!Circular_Buffer_Full(handle))
	{
		handle->pBuffer[handle->Head] = data;
		handle->Head = advance_headtail_value(handle->Head, handle->BufferMaxSize);
		result = 0;
	}

	return result;
}

int Circular_Buffer_Get(Cbuf_handle handle, uint8_t* data)
{
	assert(handle && handle->pBuffer);
	int result = -1;

	if (!Circular_Buffer_Empty(handle))
	{
		*data = handle->pBuffer[handle->Tail];
		handle->Tail = advance_headtail_value(handle->Tail, handle->BufferMaxSize);
		result = 0;
	}

	return result;
}

bool Circular_Buffer_Empty(Cbuf_handle handle)
{
	assert(handle);
	return(handle->Head == handle->Tail);
}

bool Circular_Buffer_Full(Cbuf_handle handle)
{
	assert(handle);
	return advance_headtail_value(handle->Head, handle->BufferMaxSize) == handle->Tail;
}

size_t Circular_Buffer_Capacity(Cbuf_handle handle)
{
	assert(handle);
	return handle->BufferMaxSize - 1;
}

size_t Circular_Buffer_Size(Cbuf_handle handle)
{
	assert(handle);
	size_t size = handle->BufferMaxSize - 1;

	if (!Circular_Buffer_Full(handle))
	{
		if (handle->Head >= handle->Tail)
			size = handle->Head - handle->Tail;
		else
			size = handle->BufferMaxSize + handle->Head - handle->Tail;
	}

	return size;
}

int Circular_Buffer_Peek(Cbuf_handle handle, uint8_t* pData, uint32_t look_ahead_counter)
{
	int result = -1;
	size_t pos;

	assert(handle && pData && handle->pBuffer);

	do
	{
		if (Circular_Buffer_Empty(handle) || look_ahead_counter > Circular_Buffer_Size(handle))
			break;
		pos = handle->Tail;
		for (int i = 0; i < look_ahead_counter; ++i)
		{
			pData[i] = handle->pBuffer[pos];
			pos = advance_headtail_value(pos, handle->BufferMaxSize);
		}
		result = 0;
	} while (0);

	return result;
}