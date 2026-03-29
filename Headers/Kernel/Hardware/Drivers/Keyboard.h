#ifndef _KEYBOARD_H
#define _KEYBOARD_H

#include <Kernel/Common/Types.h>
#include <Kernel/Hardware/Interrupts.h>

typedef struct
{
    Port dataPort;
    Port commandPort;

    uint8_t lastKey;
    uint8_t lastKeyPressed;

    uint8_t wasRepeat;

    uint8_t somethingCoolPressed;
    uint8_t pausePressed;
    uint8_t prtscrPressed;

    // Stores if each key is up or down
    // 1 if pressed
    uint8_t keys[256];
} KeyboardDriver;

/*
 * Params:
 * pKeyboard - The pointer to the keyboard driver to initialize.
*/
int Keyboard_Init(KeyboardDriver* pKeyboard);

/*
 * A function to be passed to the Interrupt Manager to recieve interrupts.
 *
 * Params:
 * pKeyboard - The pointer to the keyboard driver to initialize.
*/
void Keyboard_RecieveInterrupt(void* pKeyboard, uint32_t esp);

/*
 * Params:
 * pKeyboard - The pointer to the keyboard driver to dispose.
*/
void Keyboard_Dispose(KeyboardDriver* pKeyboard);

#endif //_KEYBOARD_H