#include "cpu.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    CPU cpu = {0};
    Memory mem = {0};

    mem_init(&mem);
    cpu_reset(&cpu);

    cpu.cs = 0x0000;
    cpu.ip = 0x7C00;

    FILE* f = fopen("examples/boot.bin", "rb");
    if (!f) {
        printf("Não achei examples/boot.bin - criando teste dummy\n");
        // MOV AX,5 ; HLT
        mem.data[0x7C00] = 0xB8;
        mem.data[0x7C01] = 0x05;
        mem.data[0x7C02] = 0x00;
        mem.data[0x7C03] = 0xF4;
    } else {
        fread(&mem.data[0x7C00], 1, 512, f);
        fclose(f);
        printf("Carregado boot.bin em 0x7C00\n");
    }

    printf("Iniciando em %04X:%04X\n", cpu.cs, cpu.ip);

    while (1) {
        uint32_t phys = phys_addr(cpu.cs, cpu.ip);
        uint8_t op = cpu_fetch(&cpu, &mem);
        printf("CS:IP %04X:%04X (phys %05X) -> OP %02X\n", cpu.cs, cpu.ip-1, phys, op);
        if (op == 0xF4) {
            printf("HLT encontrado. Parou.\n");
            break;
        }
        if (cpu.ip > 0x7C00 + 16) {
            printf("Limite de teste atingido, saindo.\n");
            break;
        }
    }
    return 0;
}
