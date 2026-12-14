// include/cpu.h
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef union {
    struct { uint8_t al, ah; };
    uint16_t ax;
} Reg16;

typedef struct {
    // Gerais
    Reg16 ax, bx, cx, dx;
    // Índice e Ponteiros
    uint16_t si, di, bp, sp;
    // Segmento
    uint16_t cs, ds, es, ss;
    // Controle
    uint16_t ip;
    uint16_t flags;
} CPU;

typedef struct {
    uint8_t data[1024 * 1024]; // 1MB do 8086
} Memory;

// Funções que vamos implementar
uint32_t phys_addr(uint16_t seg, uint16_t off);
uint8_t mem_read8(Memory* mem, uint32_t phys);
void mem_write8(Memory* mem, uint32_t phys, uint8_t val);
