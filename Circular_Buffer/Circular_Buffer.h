#ifndef CIRCULAR_BUFFER_H_H
#define CIRCULAR_BUFFER_H_H

#include <stdbool.h>
#include <stdint.h>

///declare circular buffer structure
typedef struct circular_buffer_t circular_buffer_t;

/// convert to Handle for user use

typedef circular_buffer_t* Cbuf_handle;


/** API Define*/

// User Initialize the circular buffer container
Cbuf_handle Circular_Buffer_Init(uint8_t *pBuf, size_t size);

// User destroy the circular buffer container
void Circular_Buffer_Free(Cbuf_handle handle);

// User Reset the circular buffer container
void Circular_Buffer_Reset(Cbuf_handle handle);

// User add data to the circular buffer container
void Circular_Buffer_Put(Cbuf_handle handle, uint8_t data);

// Add Reject Check if the circular buffer container is full
int Circular_Buffer_Try_Put(Cbuf_handle handle, uint8_t data);

//User get value from the circular buffer container
int Circular_Buffer_Get(Cbuf_handle handle, uint8_t* data);

//User Check the circular buffer container is empty
bool Circular_Buffer_Empty(Cbuf_handle handle);

//User Check the circular buffer container is full;
bool Circular_Buffer_Full(Cbuf_handle handle);

//User Check the capacity of the circular buffer conatainer
size_t Circular_Buffer_Capacity(Cbuf_handle handle);

//User Check the number of elements stored in the circular buffer container
size_t Circular_Buffer_Size(Cbuf_handle handle);

//Look ahead at value store in the circluar buffer without removing data
int Circular_Buffer_Peek(Cbuf_handle handle, uint8_t *pData, uint32_t look_ahead_counter);



#endif //CIRCULAR_BUFFER_H_H