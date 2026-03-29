#include <Kernel/MemoryManager.h>
#include <Kernel/Kernel.h>

typedef struct MemChunk MemoryChunk;
typedef struct MemChunk
{
	// If the block is free or not
	uint8_t allocated;
	// The size of memory allocated
	uint64_t size;

	// The pointer to the previous block in memory
	MemoryChunk* pPrevBlock;
	// The pointer to the next block in memory
	MemoryChunk* pNextBlock;
} __attribute__((packed)) MemoryChunk;

static uint64_t memorySize = 0;
static MemoryChunk* memoryStart = 0;

uint8_t MemoryManager_Init(uint64_t start, uint64_t size)
{
	memorySize = size;

	if (size < sizeof(MemoryChunk))
		return 0;
	
	memoryStart = (MemoryChunk*)start;
	memoryStart->allocated = FALSE;
	memoryStart->size = size - sizeof(MemoryChunk);
	memoryStart->pPrevBlock = NULL;
	memoryStart->pNextBlock = NULL;
	
	return 1;
}

void* malloc(uint64_t size)
{
	MemoryChunk* currentChunk = memoryStart;
	while (currentChunk)
	{
		// If it is allocated go to the next chunk
		if (currentChunk->allocated)
			goto nextchunk;
		
		if (currentChunk->size == size)
		{
			// Immediately mark it as allocated
			currentChunk->allocated = TRUE;
			// Break since a chunk was found
			break;
		}
		
		// A chunk that is bigger than the target size must only be used
		// if the chunk has enough space for another
		if (currentChunk->size >= size + sizeof(MemoryChunk))
		{
			// Immediately mark it as allocated
			currentChunk->allocated = TRUE;
			// Break since a chunk was found
			break;
		}

nextchunk:
		// If the chunk wasn't good then go to the next
		currentChunk = currentChunk->pNextBlock;
	}

	if (currentChunk == NULL)
		return NULL;
	
	// If the chunk needs a resize, do so.
	if (currentChunk->size > size)
	{
		MemoryChunk* newChunk = currentChunk + sizeof(MemoryChunk) + size;
		newChunk->size = currentChunk->size - (size + sizeof(MemoryChunk));
		newChunk->allocated = FALSE;
		newChunk->pNextBlock = currentChunk->pNextBlock;
		newChunk->pPrevBlock = currentChunk;

		currentChunk->pNextBlock = newChunk;
	}
	
	currentChunk->size = size;
	return (void*)currentChunk + sizeof(MemoryChunk);
}

void free(void* block)
{
	// Check if the block is outside of the memory
	if ((uint64_t)block - sizeof(MemoryChunk) < (uint64_t)memoryStart)
		return;
	
	// Also a check if it's outside of the memory
	if ((uint64_t)block > (uint64_t)memoryStart + memorySize)
		return;
	
	MemoryChunk* chunk = (MemoryChunk*)(block - sizeof(MemoryChunk));

	// Check for double free
	if (!chunk->allocated)
	{
		Kernel_HOLYSHIT();
		return;
	}
	
	uint8_t othersAllocated = 1;
	if (chunk->pNextBlock)
		if (!chunk->pNextBlock->allocated)
			othersAllocated = 0;
	if (chunk->pPrevBlock)
		if (!chunk->pPrevBlock->allocated)
			othersAllocated = 0;
	
	if (othersAllocated)
	{
		chunk->allocated = FALSE;
		return;
	}
	
	if (chunk->pNextBlock)
	if (!chunk->pNextBlock->allocated)
	{
		MemoryChunk* nextNextBlock = chunk->pNextBlock->pNextBlock;
		uint64_t nextSize = chunk->pNextBlock->size;
		for (uint8_t* i = (uint8_t*)chunk->pNextBlock; 
			i != (uint8_t*)chunk->pNextBlock + sizeof(MemoryChunk); i++)
				*((uint8_t*)i) = 0;
		
		chunk->size += sizeof(MemoryChunk) + nextSize;
		chunk->pNextBlock = nextNextBlock;
	}
	
	if (chunk->pPrevBlock)
	if (!chunk->pPrevBlock->allocated)
	{
		chunk->pPrevBlock->size += chunk->size + sizeof(MemoryChunk);
		chunk->pPrevBlock->pNextBlock = chunk->pNextBlock;
	}

	// Clear the memory chunk data if either of the surrounding blocks 
	// aren't allocated
	if (!othersAllocated)
		for (uint8_t* i = (uint8_t*)chunk; 
			i != (uint8_t*)chunk + sizeof(MemoryChunk); i++)
			*((uint8_t*)i) = 0;
	
	chunk->allocated = FALSE;
}

void MemoryManager_Dispose()
{
	// Zero out the usable memory
	for (uint64_t i = 0; i < memorySize; i++)
		*((uint8_t*)i) = NULL;
}