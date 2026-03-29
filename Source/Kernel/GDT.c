#include <Kernel/GDT.h>

// Not sure why the compiler gets mad at using an array but whatever
// ill put this here for now just to get it to shut up
void __stack_chk_fail_local(void)
{}

void SegDesc_Init(SegmentDescriptor* pSegDesc, uint32_t base, 
    uint32_t limit, uint8_t flags)
{
    uint8_t* target = (uint8_t*)pSegDesc;

    if (limit <= 65536)
        target[6] = 0x40;
    else
    {
        if ((limit & 0xFFF) != 0xFFF)
            limit = (limit >> 12) - 1;
        else
            limit = limit >> 12;
        
        target[6] = 0xC0;
    }

    target[0] = limit & 0xFF;
    target[1] = (limit >> 8) & 0xFF;
    target[6] |= (limit >> 16) & 0xF;

    target[2] = base & 0xFF;
    target[3] = (base >> 8) & 0xFF;
    target[4] = (base >> 16) & 0xFF;
    target[7] = (base >> 24) & 0xFF;

    target[5] = flags;
}

uint32_t SegDesc_GetBase(SegmentDescriptor* pSegDesc)
{
    uint8_t* target = (uint8_t*)pSegDesc;

    uint32_t result = target[7];
    result = (result << 8) + target[4];
    result = (result << 8) + target[3];
    result = (result << 8) + target[2];

    return result;
}

uint32_t SegDesc_GetLimit(SegmentDescriptor* pSegDesc)
{
    uint8_t* target = (uint8_t*)pSegDesc;
    
    uint32_t result = target[6] & 0xF;
    result = (result << 8) + target[1];
    result = (result << 8) + target[0];

    if ((target[6] & 0xC0) == 0xC0)
        result = (result << 12) | 0xFFF;

    return result;
}

void GDT_Init(GlobalDescriptorTable* pGdt)
{
    SegDesc_Init(&pGdt->nullSegmentSelector, 0, 0, 0);
    SegDesc_Init(&pGdt->unusedSegmentSelector, 0, 0, 0);
    SegDesc_Init(&pGdt->codeSegmentSelector, 0, 64 * 1024 * 1024, 0x9A);
    SegDesc_Init(&pGdt->dataSegmentSelector, 0, 64 * 1024 * 1024, 0x92);

    uint32_t i[2];
    i[1] = (uint32_t)pGdt;
    i[0] = sizeof(GlobalDescriptorTable) << 16;

    asm volatile("lgdt (%0)": :"p" (((uint8_t*)i) + 2));
}

void GDT_Free(GlobalDescriptorTable* pGdt)
{
    // Should unload but whatever
    // Having clean code is for losers
}

uint16_t GDT_GetCodeSegmentOffset(GlobalDescriptorTable* pGdt)
{
    return (uint8_t*)(&pGdt->codeSegmentSelector) - (uint8_t*)pGdt;
}

uint16_t GDT_GetDataSegmentOffset(GlobalDescriptorTable* pGdt)
{
    return (uint8_t*)(&pGdt->dataSegmentSelector) - (uint8_t*)pGdt;
}