// src/core/memory/mmu.c
#include "cpu.h"

uint32_t phys_addr(uint16_t seg, uint16_t off) {
    return (seg << 4) + off; // a fórmula mágica do 8086
}

uint8_t mem_read8(Memory* mem, uint32_t phys) {
    return mem->data[phys & 0xFFFFF]; // máscara de 20 bits
}
void mem_write8(Memory* mem, uint32_t phys, uint8_t val) {
    mem->data[phys & 0xFFFFF] = val;
}
