#include "cpu.h"
#include <stdio.h>

int main() {
    CPU cpu = {0};
    Memory mem = {0};

    cpu.cs = 0x0000;
    cpu.ip = 0x7C00; // onde BIOS carrega bootsector
    cpu.ax.ax = 0x1234;

    printf("AX = 0x%04X (AH=0x%02X AL=0x%02X)\n", cpu.ax.ax, cpu.ax.ah, cpu.ax.al);
    printf("Endereco fisico CS:IP = 0x%05X\n", phys_addr(cpu.cs, cpu.ip));
    return 0;
}
