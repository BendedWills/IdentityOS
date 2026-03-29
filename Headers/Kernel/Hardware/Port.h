#ifndef _PORT_H
#define _PORT_H

#include <Kernel/Common/Types.h>

#define PORT_TYPE_8BIT  0
#define PORT_TYPE_8BIT_SLOW  1
#define PORT_TYPE_16BIT 2
#define PORT_TYPE_32BIT 3

typedef struct
{
    uint8_t portType;
    uint16_t portNumber;
} Port;

/*
 * Params:
 * pPort - The pointer to the port to initialize
 * portType - One of PORT_TYPE_8BIT, PORT_TYPE_8BIT_SLOW, PORT_TYPE_16BIT, PORT_TYPE_32BIT
 * portNumber - The.. the port number
*/
int Port_Init(Port* pPort, uint8_t portType, uint16_t portNumber);
/*
 * Writes an 8bit unsigned integer to a given port.
 * 
 * Params:
 * pPort - The pointer to the port to write to
 * data - An 8bit unsigned integer to write.
*/
int Port_Write8(Port* pPort, uint8_t data);
/*
 * Reads an 8bit unsigned integer from a given port.
 * 
 * Params:
 * pPort - The pointer to the port to read from
*/
uint8_t Port_Read8(Port* pPort);
/*
 * Writes an 8bit unsigned integer to a given port.
 * 
 * Params:
 * pPort - The pointer to the port to write to
 * data - An 8bit unsigned integer to write.
*/
int Port_Write8Slow(Port* pPort, uint8_t data);
/*
 * Reads an 8bit unsigned integer from a given port.
 * 
 * Params:
 * pPort - The pointer to the port to read from
*/
uint8_t Port_Read8Slow(Port* pPort);
/*
 * Writes a 16bit unsigned integer to a given port.
 * 
 * Params:
 * pPort - The pointer to the port to write to
 * data - A 16bit unsigned integer to write.
*/
int Port_Write16(Port* pPort, uint16_t data);
/*
 * Reads a 16bit unsigned integer from a given port.
 * 
 * Params:
 * pPort - The pointer to the port to read from
*/
uint16_t Port_Read16(Port* pPort);
/*
 * Writes a 32bit unsigned integer to a given port.
 * 
 * Params:
 * pPort - The pointer to the port to write to
 * data - A 32bit unsigned integer to write.
*/
int Port_Write32(Port* pPort, uint32_t data);
/*
 * Reads a 32bit unsigned integer from a given port.
 * 
 * Params:
 * pPort - The pointer to the port to read from
*/
uint32_t Port_Read32(Port* pPort);

#endif //_PORT_H