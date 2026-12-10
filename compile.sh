#!/bin/sh
#Group: Kait Tucker, Cecilia Rosado, Bradley Chaurand

#make an empty disk
dd if=/dev/zero of=diskc.img bs=512 count=1000
#compile the bootloader
nasm bootload.asm
#put the booatloader at sector 0
dd if=bootload of=diskc.img bs=512 count=1 conv=notrunc

#compile the c part of the kernel
bcc -ansi -c -o kernel_c.o kernel.c
#compile the assembly part of the kernel
as86 kernel.asm -o  kernel_asm.o
#link them together into one kernel
ld86 -o kernel -d kernel_c.o kernel_asm.o

#assemble userlib.asm
as86 userlib.asm -o userlib.o


#compile shell.c
bcc -ansi -c -o shell_c.o shell.c
#link userlib.o
ld86 -o shell -d shell_c.o userlib.o

#compile the loadFile
gcc -o loadFile loadFile.c
#loads kernel on to diskc.img
./loadFile kernel
#loads shell on to diskc.img
./loadFile shell
#loads message.txt onto diskc.img
./loadFile message.txt

#compile and load tstpr1
bcc -ansi -c -o tstpr1.o tstpr1.c
as86 -o userlib.o userlib.asm
ld86 -d -o tstpr1 tstpr1.o userlib.o
./loadFile tstpr1

#compile and load tstpr2
bcc -ansi -c -o tstpr2.o tstpr2.c
as86 -o userlib.o userlib.asm
ld86 -d -o tstpr2 tstpr2.o userlib.o
./loadFile tstpr2

#compile and load tstpr3
bcc -ansi -c -o tstpr3.o tstpr3.c
as86 -o userlib.o userlib.asm
ld86 -d -o tstpr3 tstpr3.o userlib.o
./loadFile tstpr3
#
#load in big big
./loadFile bigbig.txt

#compile and load number
bcc -ansi -c -o number.o number.c
ld86 -d -o number number.o userlib.o
./loadFile number

#compile and load letter
bcc -ansi -c -o letter.o letter.c
ld86 -d -o letter letter.o userlib.o
./loadFile letter


# command to run basic-os in qemu kvm
# qemu-system-x86_64 -drive file=diskc.img,format=raw,if=ide -enable-kvm
#
# u need to have qemu installed first though to run

# a little flag handler to run os in qemu vm when given -v
while getopts ":v" option; do
	case $option in
		v)
			# remove -enable-kvm flag to run as emulation. I think that should allow you 
			# to inspect stuff like the regiters. It will also drop the warning:
			# qemu-system-x86_64: warning: host doesn't support requested feature: CPUID.80000001H:ECX.svm [bit 2]
			qemu-system-x86_64 -drive file=diskc.img,format=raw,if=ide -enable-kvm &
			exit 0
	esac
done

# run the simulator
java -jar simulator.jar


