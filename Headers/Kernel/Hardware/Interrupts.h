#ifndef _INTERRUPTS_H
#define _INTERRUPTS_H

#include <Kernel/Common/Types.h>
#include <Kernel/Hardware/Port.h>
#include <Kernel/GDT.h>

typedef struct
{
    uint16_t handlerAddressLow;
    uint16_t gdtCodeSegmentSelector;
    uint8_t reserved;
    uint8_t access;
    uint16_t handlerAddressHigh;
} __attribute__((packed)) GateDescriptor;

typedef struct
{
    uint16_t size;
    uint32_t base;
} __attribute__((packed)) IDTPointer;

/*
 * This struct is a base for any others that will handle interrupts
*/
typedef struct
{
    void* self;
    //                      Self   ESP
    void (*HandleInterrupt)(void*, uint32_t);
} InterruptHandler;

/*
 * Params:
 * pIntMan - The pointer to the Interrupt Manager
 * pGdt - The pointer to the Global Descriptor Table
 * 
 * Returns:
 * 1 - If the initialization succeeded
 * 0 - If the initialization failed.
*/
int Interrupts_Init(GlobalDescriptorTable* pGdt);

/*
 * Tells the processor to start sending interrupts.
*/
void Interrupts_Activate();

/*
 * Binds a given Interrupt Handler to recieve certain types of interrupts.
 *
 * Params:
 * interruptNumber - The interrupt that this handler will be handling
 * pIntHandler - The pointer to the Interrupt Handler
 * self - A void pointer for the Interrupt Handler's self object.
*/
void Interrupts_BindInterruptHandler(uint8_t interruptNumber, 
    InterruptHandler* pIntHandler);

uint32_t Interrupts_HandleInterrupt(uint8_t interruptNumber, uint32_t esp);

void Interrupts_IgnoreInterruptRequest();
uint32_t Interrupts_HandleInterruptRequest0x00();
uint32_t Interrupts_HandleInterruptRequest0x01();

void Interrupts_Deactivate();

#endif //_INTERRUPTS_H