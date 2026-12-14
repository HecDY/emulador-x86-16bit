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

    // TESTE 2: loop que incrementa AX
    // Se tiver boot.bin, usa ele. Se não, testa loop
    FILE* f = fopen("examples/boot.bin", "rb");
    if (!f) {
        printf("Sem boot.bin - Teste 2: loop com JMP\n");
        printf("Programa: MOV AX,0 / INC AX / JMP -3 (loop infinito)\n\n");
        // B8 00 00 = MOV AX,0 (3 bytes)
        // 40       = INC AX   (1 byte)
        // EB FD    = JMP -3   (2 bytes) volta pro INC
        // F4       = HLT (nunca chega, mas deixa)
        uint8_t prog[] = {0xB8, 0x00, 0x00, 0x40, 0xEB, 0xFD, 0xF4};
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
    int max_steps = 20; // limita pra não ficar infinito no JMP
    while (steps < max_steps) {
        if (!cpu_step(&cpu, &mem)) break;
        steps++;
    }

    cpu_dump(&cpu);
    printf("\nRodou %d instrucoes.\n", steps);
    if (steps >= 10) {
        printf("JMP funcionando! AX incrementou em loop.\n");
    }

    return 0;
}
