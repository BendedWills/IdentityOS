#include <Kernel/Hardware/Interrupts.h>
#include <Kernel/Terminal.h>

static GateDescriptor interruptDescriptorTable[256];
static InterruptHandler* interruptHandlers[256];
static Port picMasterCommand;
static Port picMasterData;
static Port picSlaveCommand;
static Port picSlaveData;

static void Interrupts_SetIDTEntry(
    uint8_t interruptNumber, 
    uint16_t codeSegmentSelectorOffset,
    void (*handler)(),
    uint8_t descriptorPrivilegeLevel,
    uint8_t descriptorType
    )
{
    const uint8_t IDT_DESC_PRESENT = 0x80;

    interruptDescriptorTable[interruptNumber].handlerAddressLow = 
        ((uint32_t)handler) & 0xFFFF;
    interruptDescriptorTable[interruptNumber].handlerAddressHigh = 
        ((uint32_t)handler >> 16) & 0xFFFF;
    interruptDescriptorTable[interruptNumber].gdtCodeSegmentSelector = 
        codeSegmentSelectorOffset;
    interruptDescriptorTable[interruptNumber].access = 
        IDT_DESC_PRESENT | ((descriptorPrivilegeLevel & 3) << 5) |
        descriptorType;
    interruptDescriptorTable[interruptNumber].reserved = 0;
}

int Interrupts_Init(GlobalDescriptorTable* pGdt)
{
    Port_Init(&picMasterCommand, PORT_TYPE_8BIT_SLOW, 0x20);
    Port_Init(&picMasterData, PORT_TYPE_8BIT_SLOW, 0x21);
    Port_Init(&picSlaveCommand, PORT_TYPE_8BIT_SLOW, 0xA0);
    Port_Init(&picSlaveData, PORT_TYPE_8BIT_SLOW, 0xA1);

    uint16_t codeSegment = GDT_GetCodeSegmentOffset(pGdt);
    const uint8_t IDT_INTERRUPT_GATE = 0xE;

    for (uint16_t i = 0; i < 256; i++)
        Interrupts_SetIDTEntry(
            i, // i'th entry
            codeSegment, // Code segment offset from the GDT
            &Interrupts_IgnoreInterruptRequest, // The address of the ignore interrupt function for the handler
            0, // Priviliges is zero for kernel space
            IDT_INTERRUPT_GATE // no fucking idea
        );
    
    // Timer
    Interrupts_SetIDTEntry(
        0x00 + 0x20, // +0x20 because that's how it is in the assembly
        codeSegment, // Code segment offset from the GDT
        &Interrupts_HandleInterruptRequest0x00, // The interrupt handler
        0, // Priviliges is zero for kernel space
        IDT_INTERRUPT_GATE // no fucking idea
    );

    // Keyboard
    Interrupts_SetIDTEntry(
        0x01 + 0x20, // +0x20 because that's how it is in the assembly
        codeSegment, // Code segment offset from the GDT
        &Interrupts_HandleInterruptRequest0x01, // The interrupt handler
        0, // Priviliges is zero for kernel space
        IDT_INTERRUPT_GATE // no fucking idea
    );

    // Do port shit
    {
        if (!Port_Write8Slow(&picMasterCommand, 0x11)) return 0;
        if (!Port_Write8Slow(&picSlaveCommand, 0x11)) return 0;

        // Each PIC gets 8 different interrupts that it can use.

        // Tells the master PIC to add 0x20 to any interrupt that it recieves
        if (!Port_Write8Slow(&picMasterData, 0x20)) return 0;
        // Tells the master PIC to add 0x28 to any interrupt that it recieves
        if (!Port_Write8Slow(&picSlaveData, 0x28)) return 0;

        // So the master PIC gets 0x20 through 0x27 for it's interrupts
        // and the slave PIC gets 0x28 through 0x30 for it's interrupts.

        // Tells the master PIC it's the master
        if (!Port_Write8Slow(&picMasterData, 0x04)) return 0;
        // Tells the slave PIC it's the slave
        if (!Port_Write8Slow(&picSlaveData, 0x02)) return 0;

        if (!Port_Write8Slow(&picMasterData, 0x01)) return 0;
        if (!Port_Write8Slow(&picSlaveData, 0x01)) return 0;

        if (!Port_Write8Slow(&picMasterData, 0x00)) return 0;
        if (!Port_Write8Slow(&picSlaveData, 0x00)) return 0;
    }

    // Create the Interrupt Descriptor Table pointer and tell the
    // processor to use it.
    {
        IDTPointer idt;
        idt.size = 256 * sizeof(GateDescriptor) - 1;
        idt.base = (uint32_t)interruptDescriptorTable;

        asm volatile("lidt %0" : : "m" (idt));
    }

    return 1;
}

void Interrupts_Activate()
{
    asm("sti");
}

void Interrupts_BindInterruptHandler(uint8_t interruptNumber,
    InterruptHandler* pIntHandler)
{
    interruptHandlers[interruptNumber] = pIntHandler;
}

uint32_t Interrupts_HandleInterrupt(uint8_t interruptNumber, uint32_t esp)
{
    if (interruptHandlers[interruptNumber] != 0)
        interruptHandlers[interruptNumber]->HandleInterrupt(
            interruptHandlers[interruptNumber]->self, esp);

    if (0x20 <= interruptNumber && interruptNumber < 0x30)
    {
        if (!Port_Write8Slow(&picMasterCommand, 0x20)) return 0;
        if (0x28 <= interruptNumber)
            if (!Port_Write8Slow(&picSlaveCommand, 0x20)) return 0;
    }
    
    return esp;
}

void Interrupts_Deactivate()
{
    asm("cli");

    for (uint16_t i = 0; i < 256; i++)
        interruptHandlers[i] = (InterruptHandler*)0;
}