#pragma once
#ifndef MEMORY_H_H
#define MEMORY_H_H

#ifdef __cplusplus
extern "C"{
#endif //__cplusplus
	void* aligned_malloc(size_t align, size_t size);
	void aligned_free(void* ptr);
#ifdef __cplusplus
	}
#endif //__cplusplus

#endif //MEMORY_H_H