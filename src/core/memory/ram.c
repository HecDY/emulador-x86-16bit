// src/core/memory/ram.c
#include "cpu.h"
#include <string.h>

void mem_init(Memory* mem) {
    memset(mem->data, 0, sizeof(mem->data));
}

uint16_t mem_read16(Memory* mem, uint32_t phys) {
    // little-endian: byte baixo primeiro
    return mem->data[phys & 0xFFFFF] | (mem->data[(phys+1) & 0xFFFFF] << 8);
}
void mem_write16(Memory* mem, uint32_t phys, uint16_t val) {
    mem->data[phys & 0xFFFFF] = val & 0xFF;
    mem->data[(phys+1) & 0xFFFFF] = val >> 8;
}
