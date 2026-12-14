# emulador-x86-16bit 🧠💤

> Um emulador 8086 16-bit que começou com o sonho de rodar o DOS e terminou rodando `MOV AX, 5 + 3`.

[Status](https://img.shields.io/badge/status-preguiça%20crítica-yellow) [AX](https://img.shields.io/badge/AX%3D-8-brightgreen) [Feito com](https://img.shields.io/badge/feito%20com-café%20e%20teimosia-brown)

### Aviso honesto

Esse projeto **NÃO está completo**. E provavelmente nunca vai estar.

Comecei achando que ia emular um PC inteiro, bootar DOS, rodar Doom. No meio do caminho descobri que o 8086 tem 500 variações de opcode, ModR/M, FLAGS, segmentação maluca e eu só queria ver o `AX` virar `8`.

Então parei no v0.3 e tá ótimo.

### O que funciona (juro que funciona)

Roda isso aqui e você vai ver mágica acontecer:

```asm
B8 00 00    ; MOV AX, 0
40          ; INC AX
EB FD       ; JMP -3  (volta pro INC, loop infinito de preguiça)
```

O emulador faz:

- ✅ Memória de 1MB (1024 * 1024 bytes, igualzinho o 8086)
- ✅ Registradores `AX, BX, CX, DX, SI, DI, BP, SP, CS, DS, ES, SS, IP, FLAGS`
- ✅ `MOV reg16, imm16` (B8-BF)
- ✅ `ADD AX, imm16`
- ✅ `INC reg16` (40-47)
- ✅ `JMP rel8 / rel16` (EB / E9) - loop funciona!
- ✅ `NOP` e `HLT`
- ✅ `make run` e ver `SUCESSO! AX=10`

Basicamente uma calculadora que sabe fazer loop.

### O que NÃO funciona (quase tudo)

- ❌ FLAGS de verdade (ZF, CF, OF...) - então nada de `JZ`, `JNZ`, `if`
- ❌ `CMP`, `SUB`, `AND`, `OR`, `XOR`
- ❌ `PUSH`, `POP`, `CALL`, `RET` (sem stack não chama função)
- ❌ ModR/M - tipo `MOV AX, [BX+SI]` - 70% do x86 é isso e eu ignorei lindamente
- ❌ `INT 10h`, vídeo, teclado, disco, som, vida
- ❌ Rodar qualquer coisa real. Nem `Hello World` de bootsector ainda.

Se você tentar rodar um binário de DOS, ele vai falar `OPCODE XX NAO IMPLEMENTADO!` e ir embora.

### Como rodar (sem cair na armadilha do `make clean`)

**IMPORTANTE:** tem que estar na raiz, onde tá o `Makefile`. Se rodar dentro de `src/` vai dar `Sem regra para processar o alvo 'clean'` e você vai achar que quebrou tudo.

```bash
cd ~/Documentos/emulador-x86-16bit

# compila e roda o teste de loop
make clean && make run

# ou sem Makefile
gcc -Wall -Wextra -g -Iinclude $(find src -name "*.c") -o emu && ./emu
```

Saída esperada:

```
Sem boot.bin - Teste v0.3: loop com JMP
[IP 0000:7C00] OP B8 -> MOV AX, 0x0000
[IP 0000:7C03] OP 40 -> INC reg 0
[IP 0000:7C04] OP EB -> JMP rel8 -3
...
AX=000A
SUCESSO v0.3! JMP funcionando, AX=10
```

Se deu `AX=000A`, pode abrir uma cerveja. Você emulou um 8086.

### Estrutura de pastas que eu jurava que ia usar inteira

```
src/core/cpu/      -> onde a mágica (pouca) acontece
src/core/memory/   -> 1MB de puro malloc
src/instructions/  -> vazia, deixei pra "depois"
src/io/            -> também vazia, futuro distante
include/           -> cpu.h, flags.h
examples/          -> bota seu boot.bin aqui se for corajoso
```

### Por que parei?

1.  Descobri que emular x86 é tipo tentar entender a receita de bolo da sua avó - tem 500 exceções
2.  `make` só funciona na raiz e eu já perdi 3 horas nisso
3.  Preguiça. Muita preguiça. Preguiça-driven development é uma metodologia válida.

### Roadmap que nunca vai acontecer

- [x] v0.1 - Memória + Registradores
- [x] v0.2 - MOV + ADD + HLT (AX=8, chorei)
- [x] v0.3 - JMP + loop (AX=10, loop infinito)
- [ ] v0.4 - FLAGS + JZ/JNZ (precisa pra fazer `if`, preguiça)
- [ ] v0.5 - Stack CALL/RET (pra chamar função)
- [ ] v0.6 - ModR/M (o boss final)
- [ ] v1.0 - Bootar DOS e rodar DOOM (kkkk)

### Contribuindo

Quer terminar pra mim? Fica à vontade. Abre PR.

Quer só rir da minha preguiça? Também vale. Deixa uma estrela.

### Autor

Feito por **Hector (HecDY)** entre um `make clean` que não funcionava porque eu tava na pasta errada e um `git add .` dentro de `src/core/cpu`.

Licença: MIT - faz o que quiser, só não me cobra pra terminar.

---
> "Um emulador incompleto é melhor que nenhum emulador. Ou não." - Eu, com sono.
