GCCPARAMS = -IHeaders -m32 -nostdlib -fno-builtin -fno-exceptions -fno-leading-underscore
ASPARAMS = --32
LDPARAMS = -melf_i386

objects = \
	Build/Kernel/Asm/interruptstubs.o \
	Build/Kernel/Asm/loader.o \
	Build/Kernel/Hardware/Interrupts.o \
	Build/Kernel/Hardware/Port.o \
	Build/Kernel/Hardware/Drivers/Keyboard.o \
	Build/Kernel/GDT.o \
	Build/Kernel/Kernel.o \
	Build/Kernel/MemoryManager.o \
	Build/Kernel/Terminal.o

Build/%.o: Source/%.c
	mkdir -p $(@D)
	gcc $(GCCPARAMS) -o $@ -c $<

Build/%.o: Source/%.s
	mkdir -p $(@D)
	as $(ASPARAMS) -o $@ $<

Kernel.bin: linker.ld $(objects)
	ld $(LDPARAMS) -T $< -o Build/$@ $(objects)

Kernel.iso: Kernel.bin
	mkdir Build/Output
	mkdir Build/Output/boot
	mkdir Build/Output/boot/grub
	cp Build/$< Build/Output/boot
	echo 'set timeout=0' >> Build/Output/boot/grub/grub.cfg
	echo 'set default=0' >> Build/Output/boot/grub/grub.cfg
	echo '' >> Build/Output/boot/grub/grub.cfg
	echo 'menuentry "Identity I" {' >> Build/Output/boot/grub/grub.cfg
	echo '  multiboot /boot/Kernel.bin' >> Build/Output/boot/grub/grub.cfg
	echo '  boot' >> Build/Output/boot/grub/grub.cfg
	echo '}' >> Build/Output/boot/grub/grub.cfg
	grub-mkrescue --output=Build/$@ Build/Output
	rm -rf Build/Output
