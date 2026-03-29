#include <Kernel/Hardware/Port.h>

int Port_Init(Port* pPort, uint8_t portType, uint16_t portNumber)
{
    if (portType > PORT_TYPE_32BIT)
        return 0;
    
    pPort->portType = portType;
    pPort->portNumber = portNumber;

    return 1;
}

int Port_Write8(Port* pPort, uint8_t data)
{
    if (pPort->portType != PORT_TYPE_8BIT)
        return 0;
    
    __asm__ volatile("outb %0, %1" : : "a" (data), "Nd" (pPort->portNumber));
    
    return 1;
}

uint8_t Port_Read8(Port* pPort)
{
    if (pPort->portType != PORT_TYPE_8BIT)
        return 0;
    
    uint8_t result;
    __asm__ volatile("inb %1, %0" : "=a" (result) : "Nd" (pPort->portNumber));

    return result;
}

int Port_Write8Slow(Port* pPort, uint8_t data)
{
    if (pPort->portType != PORT_TYPE_8BIT_SLOW)
        return 0;

    __asm__ volatile("outb %0, %1\njmp 1f\n1: jmp 1f\n1:" : : "a" (data), "Nd" (pPort->portNumber));
    
    return 1;
}

uint8_t Port_Read8Slow(Port* pPort)
{
    if (pPort->portType != PORT_TYPE_8BIT_SLOW)
        return 0;
    
    uint8_t result = 0;
    __asm__ volatile("inb %1, %0" : "=a" (result) : "Nd" (pPort->portNumber));

    return result;
}

int Port_Write16(Port* pPort, uint16_t data)
{
    if (pPort->portType != PORT_TYPE_16BIT)
        return 0;
    
    __asm__ volatile("outw %0, %1" : : "a" (data), "Nd" (pPort->portNumber));

    return 1;
}

uint16_t Port_Read16(Port* pPort)
{
    if (pPort->portType != PORT_TYPE_16BIT)
        return 0;
    
    uint16_t result = 0;
    __asm__ volatile("inw %1, %0" : "=a" (result) : "Nd" (pPort->portNumber));

    return result;
}

int Port_Write32(Port* pPort, uint32_t data)
{
    if (pPort->portType != PORT_TYPE_32BIT)
        return 0;
    
    __asm__ volatile("outl %0, %1" : : "a" (data), "Nd" (pPort->portNumber));

    return 1;
}

uint32_t Port_Read32(Port* pPort)
{
    if (pPort->portType != PORT_TYPE_32BIT)
        return 0;
    
    uint32_t result = 0;
    __asm__ volatile("inl %1, %0" : "=a" (result) : "Nd" (pPort->portNumber));

    return result;
}