#pragma once
#ifndef LINKEDLIST_H_H
#define LINKEDLIST_H_H

#include <stdlib.h>
#include <stddef.h>

/**
 * Define offsetof and container_of
 */

#ifndef offsetof
#ifdef __compiler_offsetof
#define offsetof(TYPE, MEMBER) __compiler_offsetof(TYPE, MEMBER)
#else
#define offsetof(TYPE, MEMBER) ((size_t) & ((TYPE*)0)->MEMBER)
#endif
#endif // offsetof

#ifndef container_of
#define container_of(ptr, type, member) ((type *)(((char *)ptr) - (int)(&(((type*)0)->member))))
/*
#define container_of(ptr, type, member)                       \
		({                                                        \
			const __typeof__(((type*)0)->member)* __mptr = (ptr); \
			(type*)((char*)__mptr - offsetof(type, member));      \
		})*/
#endif // container_of

#ifdef __cplusplus
extern "C" {
#endif //__cplusplus

// Define Double-linked List
	typedef struct ll_head
	{
		struct ll_head* next; /* Next Pointer*/
		struct ll_head* prev; /* Previous Pointer*/
	}ll_t;

	#define list_entry(ptr, type, member) container_of(ptr, type, member)

	#define list_first_entry(head, type, member) list_entry((head)->next, type, member)

	#define list_for_each(pos, head) for(pos = (head)->next; pos != (head); pos = pos->next)

	#define list_for_each_safe(pos, n, head) \
		for(pos = (head)->next, n = pos->next; pos != (head); pos = n, n = pos->next)

	#define list_for_each_entry(pos, type, head, member)                                            \
		for(pos = list_entry((head)->next, type, member); &pos->member != (head); \
			pos = list_entry(pos->member.next, type, member))

	#define list_for_each_entry_safe(pos, type, n, head, member)            \
		for(pos = list_entry((head)->next, type, member), \
			n = list_entry(pos->member.next, type, member);   \
			&pos->member != (head); pos = n, n = list_entry(n->member.next, type, member))

/** Linked List Init*/
	#define ll_head_INIT(name) \
		{                      \
			&(name), &(name)   \
		}
	#define LIST_INIT(name) struct ll_head name = ll_head_INIT(name)

/** Linked List Add*/
	static inline void _List_add(struct ll_head* n, struct ll_head* prev, struct ll_head* next)
	{
		next->prev = n;
		n->next = next;
		n->prev = prev;
		prev->next = n;
	}

	static inline void list_add(struct ll_head* n, struct ll_head* head)
	{
		_List_add(n, head, head->next);
	}

	static inline void list_add_tail(struct ll_head* n, struct ll_head* head)
	{
		_List_add(n, head->prev, head);
	}

/** Linked List Delete*/
	static inline void _List_delete(struct ll_head* prev, struct ll_head* next)
	{
		next->prev = prev;
		prev->next = next;
	}
	static inline void list_del(struct ll_head* entry)
	{
		_List_delete(entry->prev, entry->next);
		entry->prev = NULL;
		entry->next = NULL;
	}
#ifdef __cplusplus
}
#endif //__cplusplus

#endif //LINKEDLIST_H_H