/*
 * This file defines the Global Descriptor Table (GDT) for the entire
 * operating system.
*/

#ifndef _GDT_H
#define _GDT_H

#include <Kernel/Common/Types.h>

typedef struct
{
    uint16_t limitLow;
    uint16_t baseLow;
    uint8_t baseHigh;
    uint8_t access;
    uint8_t flagsLimitHigh;
    uint8_t baseVHigh;
} __attribute__((packed)) SegmentDescriptor;

/*
 * Initializes the Segment Descriptor with the given values.
 * 
 * Params:
 * pSegDesc - The pointer to the Segment Descriptor to initialize
 * base - The pointer to the segment in memory (I think, except it's not a pointer)
 * limit - The size of the segment
 * type - Flags
*/
void SegDesc_Init(SegmentDescriptor* pSegDesc, uint32_t base, 
    uint32_t limit, uint8_t type);
/*
 * Params:
 * pSegDesc - The pointer to the Segment Descriptor
 * 
 * Returns:
 * The base address of the Segment Descriptor
*/
uint32_t SegDesc_GetBase(SegmentDescriptor* pSegDesc);
/*
 * Params:
 * pSegDesc - The pointer to the Segment Descriptor
 * 
 * Returns:
 * The size of the Segment Descriptor
*/
uint32_t SegDesc_GetLimit(SegmentDescriptor* pSegDesc);

typedef struct
{
    SegmentDescriptor nullSegmentSelector;
    SegmentDescriptor unusedSegmentSelector;
    SegmentDescriptor codeSegmentSelector; // WARNING: Not a long term good idea for security reasons
    SegmentDescriptor dataSegmentSelector;
} GlobalDescriptorTable;

/*
 * Initializes a Global Descriptor table (I know right? Wouldn't have guessed that.)
 * 
 * Params:
 * pGdt - The pointer to the Global Descriptor Table to initialize
*/
void GDT_Init(GlobalDescriptorTable* pGdt);
/*
 * Unloads the Global Descriptor Table
 * 
 * Params:
 * pGdt - The pointer to the Global Descriptor Table to free
*/
void GDT_Free(GlobalDescriptorTable* pGdt);
/*
 * Params:
 * pGdt - The pointer to the Global Descriptor Table
*/
uint16_t GDT_GetCodeSegmentOffset(GlobalDescriptorTable* pGdt);
/*
 * Params:
 * pGdt - The pointer to the Global Descriptor Table
*/
uint16_t GDT_GetDataSegmentOffset(GlobalDescriptorTable* pGdt);

#endif //_GDT_H