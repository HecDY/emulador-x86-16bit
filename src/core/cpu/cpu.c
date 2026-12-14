#include "cpu.h"
#include <stdio.h>

void cpu_reset(CPU* cpu) {
    cpu->ax.ax = 0; cpu->bx.ax = 0; cpu->cx.ax = 0; cpu->dx.ax = 0;
    cpu->si = 0; cpu->di = 0; cpu->bp = 0; cpu->sp = 0xFFFE;
    cpu->cs = 0xFFFF; cpu->ds = 0; cpu->es = 0; cpu->ss = 0;
    cpu->ip = 0x0000;
    cpu->flags = 0x0002;
}

uint8_t cpu_fetch(CPU* cpu, Memory* mem) {
    uint32_t phys = phys_addr(cpu->cs, cpu->ip);
    uint8_t opcode = mem_read8(mem, phys);
    cpu->ip++;
    return opcode;
}

uint16_t cpu_fetch16(CPU* cpu, Memory* mem) {
    uint8_t lo = cpu_fetch(cpu, mem);
    uint8_t hi = cpu_fetch(cpu, mem);
    return lo | (hi << 8);
}

bool cpu_step(CPU* cpu, Memory* mem) {
    uint16_t ip_antes = cpu->ip;
    uint8_t opcode = cpu_fetch(cpu, mem);

    printf("[IP %04X:%04X] OP %02X ", cpu->cs, ip_antes, opcode);

    switch(opcode) {
        case 0xB8: case 0xB9: case 0xBA: case 0xBB:
        case 0xBC: case 0xBD: case 0xBE: case 0xBF: {
            uint16_t imm = cpu_fetch16(cpu, mem);
            int reg = opcode - 0xB8;
            if (reg==0) cpu->ax.ax = imm;
            else if (reg==1) cpu->cx.ax = imm;
            else if (reg==2) cpu->dx.ax = imm;
            else if (reg==3) cpu->bx.ax = imm;
            else if (reg==4) cpu->sp = imm;
            else if (reg==5) cpu->bp = imm;
            else if (reg==6) cpu->si = imm;
            else if (reg==7) cpu->di = imm;
            printf("-> MOV reg %d, 0x%04X\n", reg, imm);
            break;
        }
        case 0x05: {
            uint16_t imm = cpu_fetch16(cpu, mem);
            printf("-> ADD AX, 0x%04X (antes=0x%04X)\n", imm, cpu->ax.ax);
            cpu->ax.ax += imm;
            break;
        }
        case 0xF4:
            printf("-> HLT\n");
            return false;
        default:
            printf("-> NAO IMPLEMENTADO!\n");
            return false;
    }
    return true;
}

void cpu_dump(CPU* cpu) {
    printf("\n--- REGISTRADORES ---\n");
    printf("AX=%04X BX=%04X CX=%04X DX=%04X\n", cpu->ax.ax, cpu->bx.ax, cpu->cx.ax, cpu->dx.ax);
    printf("SI=%04X DI=%04X BP=%04X SP=%04X\n", cpu->si, cpu->di, cpu->bp, cpu->sp);
    printf("CS=%04X IP=%04X FLAGS=%04X\n", cpu->cs, cpu->ip, cpu->flags);
}
