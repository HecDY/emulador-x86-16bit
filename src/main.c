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
        printf("Sem boot.bin - usando teste: MOV AX,5 + ADD AX,3 + HLT\n");
        uint8_t prog[] = {0xB8, 0x05, 0x00, 0x05, 0x03, 0x00, 0xF4};
        for (size_t i = 0; i < sizeof(prog); i++) {
            mem.data[0x7C00 + i] = prog[i];
        }
    } else {
        fread(&mem.data[0x7C00], 1, 512, f);
        fclose(f);
        printf("Carregado examples/boot.bin\n");
    }

    printf("Iniciando em %04X:%04X\n\n", cpu.cs, cpu.ip);

    int steps = 0;
    while (steps < 100) {
        if (!cpu_step(&cpu, &mem)) break;
        steps++;
    }

    cpu_dump(&cpu);

    if (cpu.ax.ax == 8) {
        printf("\nSUCESSO! AX=8 (5+3). Emulador executou!\n");
    } else {
        printf("\nAX=%d (esperado 8)\n", cpu.ax.ax);
    }

    return 0;
}
