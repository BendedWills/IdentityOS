/*
 * This is the main source file for the Identity OS kernel.
 * you probably could've guessed that from the filename
*/

#include <Kernel/Common/Types.h>
#include <Kernel/Hardware/Interrupts.h>
#include <Kernel/Hardware/Drivers/Keyboard.h>
#include <Kernel/GDT.h>
#include <Kernel/Kernel.h>
#include <Kernel/MemoryManager.h>
#include <Kernel/Terminal.h>

static GlobalDescriptorTable gdt;
static InterruptHandler keyboardInterruptHandler;
static KeyboardDriver keyboardDriver;
static uint8_t running = TRUE;

void Kernel_HOLYSHIT()
{
    Terminal_Print("An error occured!\n");
    //running = FALSE;
}

// Initializes the essentials of the Operating System (Drivers, GDT, etc..)
uint8_t Initialize(void* multibootStructure)
{
    Terminal_Init(25, 80, 15 | 0 << 4);

    Terminal_Print("Initializing\n");
    {
        GDT_Init(&gdt);

        uint32_t* memUpper = (uint32_t*)((uint64_t)multibootStructure + 8);
        uint64_t heapStart = 10 * 1024 * 1024;
        uint64_t heapSize = (*memUpper) * 1024 - heapStart - 10 * 1024 - 10 * 1024;
        MemoryManager_Init(heapStart, heapSize);
        
        if (!Interrupts_Init(&gdt))
            return FALSE;
        
        if (!Keyboard_Init(&keyboardDriver))
            return FALSE;
        
        keyboardInterruptHandler.HandleInterrupt = Keyboard_RecieveInterrupt;
        keyboardInterruptHandler.self = &keyboardDriver;

        Interrupts_BindInterruptHandler(0x21, &keyboardInterruptHandler);
    }
    
    return TRUE;
}

void InitializeTerminal()
{
    // Initialize the terminal to 25 rows, 80 columns and a white foreground.
    Terminal_Print("Welcome to the Identity Badge Terminal!\n\n");
    Terminal_Print("(admin #0/) & ");
}

void KernelMain(void* multibootStructure, uint32_t magicNumber)
{
    if (!Initialize(multibootStructure))
    {
        Terminal_Print("Failed to initialize");
        goto hang;
    }

    Terminal_Clear();
    InitializeTerminal();

    Interrupts_Activate();

hang:
    // Infinite loop because the VM will shit itself if we don't
    while (running);

    Terminal_Clear();
    GDT_Free(&gdt);
    Interrupts_Deactivate();
    Keyboard_Dispose(&keyboardDriver);
    MemoryManager_Dispose();
}

