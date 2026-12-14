#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef union {
    struct { uint8_t al, ah; };
    uint16_t ax;
} Reg16;

typedef struct {
    Reg16 ax, bx, cx, dx;
    uint16_t si, di, bp, sp;
    uint16_t cs, ds, es, ss;
    uint16_t ip;
    uint16_t flags;
} CPU;

typedef struct {
    uint8_t data[1024 * 1024];
} Memory;

uint32_t phys_addr(uint16_t seg, uint16_t off);
uint8_t mem_read8(Memory* mem, uint32_t phys);
void mem_write8(Memory* mem, uint32_t phys, uint8_t val);
void mem_init(Memory* mem);
uint16_t mem_read16(Memory* mem, uint32_t phys);
void mem_write16(Memory* mem, uint32_t phys, uint16_t val);
void cpu_reset(CPU* cpu);
uint8_t cpu_fetch(CPU* cpu, Memory* mem);
uint16_t cpu_fetch16(CPU* cpu, Memory* mem);
bool cpu_step(CPU* cpu, Memory* mem);
void cpu_dump(CPU* cpu);
