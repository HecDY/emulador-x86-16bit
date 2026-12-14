#include "cpu.h"
#include <stdio.h>

void cpu_reset(CPU* cpu) {
    cpu->cs = 0xFFFF; cpu->ip = 0x0000;
    cpu->flags = 0x0002;
}

uint8_t cpu_fetch(CPU* cpu, Memory* mem) {
    uint32_t phys = phys_addr(cpu->cs, cpu->ip);
    uint8_t opcode = mem_read8(mem, phys);
    cpu->ip++;
    return opcode;
}
