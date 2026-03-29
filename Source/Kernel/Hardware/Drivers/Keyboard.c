#include <Kernel/Hardware/Drivers/Keyboard.h>
#include <Kernel/Common/VK.h>
#include <Kernel/Terminal.h>
#include <Kernel/Kernel.h>

int Keyboard_Init(KeyboardDriver* pKeyboard)
{
	Port_Init(&pKeyboard->commandPort, PORT_TYPE_8BIT, 0x64);
	Port_Init(&pKeyboard->dataPort, PORT_TYPE_8BIT, 0x60);

	while (Port_Read8(&pKeyboard->commandPort) & 0x1)
		Port_Read8(&pKeyboard->dataPort);
	// Start recieving keyboard interrupts
	if (!Port_Write8(&pKeyboard->commandPort, 0xAE)) return 0;
	// Get current state
	if (!Port_Write8(&pKeyboard->commandPort, 0x20)) return 0;

	uint8_t status = (Port_Read8(&pKeyboard->dataPort) | 1) & ~0x10;

	// Set state
	if (!Port_Write8(&pKeyboard->commandPort, 0x60)) return 0;
	if (!Port_Write8(&pKeyboard->dataPort, status)) return 0;

	// Reactivate keyboard
	if (!Port_Write8(&pKeyboard->dataPort, 0xF4)) return 0;

	return 1;
}

void Keyboard_RecieveInterrupt(void* self, uint32_t esp)
{
	KeyboardDriver* pKeyboard = (KeyboardDriver*)self;
	uint8_t key = Port_Read8(&pKeyboard->dataPort);

	pKeyboard->wasRepeat = FALSE;

	// If an error occured
	if (!key)
		return;
	
	uint8_t character = 0;
	
	// The ending code of the pause key
	if (pKeyboard->pausePressed && key == 0xC5)
	{
		character = VK_PAUSE;

		pKeyboard->pausePressed = FALSE;
		goto checkpressed;
	}

	if (pKeyboard->somethingCoolPressed) // More special bois
	{
		switch (key & 0b01111111)
		{
			case 0x1C: character = VK_ENTER; break; // Numpad enter
			case 0x1D: character = VK_RCONTROL; break;
			case 0x38: character = VK_ALT; break; // Right-Alt
			case 0x49: character = VK_PAGEUP; break;
			case 0x51: character = VK_PAGEDOWN; break;
			case 0x4F: character = VK_END; break;
			case 0x47: character = VK_HOME; break;
			case 0x4B: character = VK_LEFT; break;
			case 0x48: character = VK_UP; break;
			case 0x4D: character = VK_RIGHT; break;
			case 0x50: character = VK_DOWN; break;
			case 0x2A: pKeyboard->prtscrPressed = TRUE; /* Scancodes. WHY THE FUCK DO YOU DO THIS TO ME!?!?!*/ break;
			case 0x52: character = VK_INSERT; break;
			case 0x53: character = VK_DELETE; break;
		}
		
		pKeyboard->somethingCoolPressed = FALSE;
		goto checkpressed;
	}
	
	// If the key was a repeat
	if (pKeyboard->lastKey == key && pKeyboard->lastKeyPressed)
		pKeyboard->wasRepeat = TRUE;
	
	// Special bois
	switch (key)
	{
		case 0xE0: pKeyboard->somethingCoolPressed = TRUE; return;
		case 0xE1: pKeyboard->pausePressed = TRUE; return;
	}
	
	// Normal keys
	switch (key & 0b01111111)
	{
		case 0x0E: character = VK_BACKSPACE; break;
		case 0x0F: character = VK_TAB; break;
		//case ?: character = VK_CLEAR; break; // what the fuck is that
		case 0x1C: character = VK_ENTER; break;
		case 0x2A: character = VK_LSHIFT; break;
		case 0x36: character = VK_RSHIFT; break;
		case 0x1D: character = VK_LCONTROL; break;
		case 0x38: character = VK_ALT; break;
		case 0x3A: character = VK_CAPSLOCK; break;
		case 0x01: character = VK_ESCAPE; break;
		case 0x39: character = VK_SPACE; break;
		case 0x46: character = VK_SCROLLLOCK; break;
		case 0x02: character = '1'; break;
		case 0x03: character = '2'; break;
		case 0x04: character = '3'; break;
		case 0x05: character = '4'; break;
		case 0x06: character = '5'; break;
		case 0x07: character = '6'; break;
		case 0x08: character = '7'; break;
		case 0x09: character = '8'; break;
		case 0x0A: character = '9'; break;
		case 0x0B: character = '0'; break;
		case 0x0C: character = '-'; break;
		case 0x0D: character = '='; break;
		case 0x1E: character = 'A'; break;
		case 0x30: character = 'B'; break;
		case 0x2E: character = 'C'; break;
		case 0x20: character = 'D'; break;
		case 0x12: character = 'E'; break;
		case 0x21: character = 'F'; break;
		case 0x22: character = 'G'; break;
		case 0x23: character = 'H'; break;
		case 0x17: character = 'I'; break;
		case 0x24: character = 'J'; break;
		case 0x25: character = 'K'; break;
		case 0x26: character = 'L'; break;
		case 0x32: character = 'M'; break;
		case 0x31: character = 'N'; break;
		case 0x18: character = 'O'; break;
		case 0x19: character = 'P'; break;
		case 0x10: character = 'Q'; break;
		case 0x13: character = 'R'; break;
		case 0x1F: character = 'S'; break;
		case 0x14: character = 'T'; break;
		case 0x16: character = 'U'; break;
		case 0x2F: character = 'V'; break;
		case 0x11: character = 'W'; break;
		case 0x2D: character = 'X'; break;
		case 0x15: character = 'Y'; break;
		case 0x2C: character = 'Z'; break;
		case 0x29: character = '`'; break;
		case 0x1A: character = '['; break;
		case 0x1B: character = ']'; break;
		case 0x2B: character = '\\'; break;
		case 0x27: character = ';'; break;
		case 0x28: character = '\''; break;
		case 0x33: character = ','; break;
		case 0x34: character = '.'; break;
		case 0x35: character = '/'; break;
	}
	
checkpressed:
	if (!((key >> 7) & 0x01))
	{
		pKeyboard->lastKeyPressed = 1;

		char* message = " ";
		message[0] = character;
		Terminal_Print(message);
	}
	
	pKeyboard->lastKey = key;
}

void Keyboard_Dispose(KeyboardDriver* pKeyboard)
{

}