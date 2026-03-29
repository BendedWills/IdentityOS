/*
 * This file contains definitions of terminal related functions, such as
 * running commands, printing to the terminal, clearing the terminal, etc..
*/

#ifndef _TERMINAL_H
#define _TERMINAL_H

#include <Kernel/Common/Types.h>

void Terminal_Init(uint64_t rows, uint64_t columns, uint8_t color);
void Terminal_SetColor(uint8_t color);
void Terminal_SetCursor(uint8_t x, uint8_t y);
uint8_t Terminal_GetCursorX();
uint8_t Terminal_GetCursorY();
void Terminal_Print(const char* message);
void Terminal_PrintHex(uint8_t num);
void Terminal_Clear();

#endif //_TERMINAL_H