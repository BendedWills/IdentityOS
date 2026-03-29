#ifndef _MEMORYMANAGER_H
#define _MEMORYMANAGER_H

#include <Kernel/Common/Types.h>

/*
 * Params:
 * start - The pointer to the start of the memory
 * size - The usable size of the memory
 *
 * Returns:
 * 1 - If initialization succeeded
 * 0 - If initialization failed
*/
uint8_t MemoryManager_Init(uint64_t start, uint64_t size);



// Allocate SIZE bytes of memory
void* malloc(uint64_t size);
// Free a block of memory
void free(void* block);



void MemoryManager_Dispose();

#endif //_MEMORYMANAGER_H