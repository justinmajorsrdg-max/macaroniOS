all: macaronios.iso

boot.o: boot.asm
	nasm -f elf32 boot.asm -o boot.o

kernel.o: kernel.cpp
	g++ -m32 -c kernel.cpp -o kernel.o -ffreestanding -O2 -Wall -Wextra -fno-exceptions -fno-rtti

kernel.bin: boot.o kernel.o linker.ld
	ld -m elf_i386 -T linker.ld -o kernel.bin boot.o kernel.o

macaronios.iso: kernel.bin
	mkdir -p isodir/boot/grub
	cp kernel.bin isodir/boot/kernel.bin
	echo 'set timeout=0' > isodir/boot/grub/grub.cfg
	echo 'set default=0' >> isodir/boot/grub/grub.cfg
	echo 'menuentry "macaroniOS" { multiboot /boot/kernel.bin }' >> isodir/boot/grub/grub.cfg
	grub-mkrescue -o macaronios.iso isodir

run: macaronios.iso
	qemu-system-i386 -cdrom macaronios.iso -display curses
