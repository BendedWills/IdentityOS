#include <Kernel/Terminal.h>

static uint64_t terminal_rows = 20;
static uint64_t terminal_columns = 40;
static uint8_t terminal_color = 0;
static uint16_t* terminal_buffer = (uint16_t*)0xB8000;
static uint8_t terminal_cursorX = 0;
static uint8_t terminal_cursorY = 0;

void Terminal_Init(uint64_t rows, uint64_t columns, uint8_t color)
{
    terminal_rows = rows;
    terminal_columns = columns;
    terminal_color = color;

    Terminal_Clear();
}

void Terminal_SetColor(uint8_t color)
{
    terminal_color = color;
}

void Terminal_SetCursor(uint8_t x, uint8_t y)
{
    terminal_cursorX = x;
    terminal_cursorY = y;
}

uint8_t Terminal_GetCursorX()
{
    return terminal_cursorX;
}

uint8_t Terminal_GetCursorY()
{
    return terminal_cursorY;
}


void Terminal_Print(const char* message)
{
    for (uint64_t i = 0; message[i] != '\0'; i++)
    {
        switch (message[i])
        {
            case '\n':
            {
                terminal_cursorY++;
                terminal_cursorX = 0;
                if (terminal_cursorY >= terminal_rows)
                    Terminal_Clear();
            }
            break;

            default:
            {
                terminal_buffer[terminal_columns * 
                    terminal_cursorY + terminal_cursorX] = 
                    (terminal_buffer[i] & 0xFF00) | message[i];
                terminal_cursorX++;

                if (terminal_cursorX >= terminal_columns)
                {
                    terminal_cursorY++;
                    terminal_cursorX = 0;
                }

                if (terminal_cursorY >= terminal_rows)
                    Terminal_Clear();
            }
            break;
        }
    }
}

void Terminal_PrintHex(uint8_t num)
{
    char* hexNum = "00";
    char* hex = "0123456789ABCDEF";
    hexNum[0] = hex[(num >> 4) & 0xF];
    hexNum[1] = hex[num & 0xF];

    Terminal_Print(hexNum);
}

void Terminal_Clear()
{
    terminal_cursorX = 0;
    terminal_cursorY = 0;
    for (uint64_t i = 0; i < terminal_columns * terminal_rows; i++)
        terminal_buffer[i] = (terminal_buffer[i] & 0xFF00) | '\0';
}