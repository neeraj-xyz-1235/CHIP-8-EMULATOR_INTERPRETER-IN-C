# Roadmap: CHIP-8 Emulator in C

Goal: build a CHIP-8 emulator in C, as a learning + resume project.

Rules:
1. One step at a time. Don't start the next until the current one works.
2. One file per step. Commit after each step.
3. Start a new chat session by saying: "read ROADMAP.md and continue".

---

## Setup
- [x] `gcc --version` works (MSYS2 / MinGW-w64)
- [x] Read PRIMER.md once, top to bottom (don't try to memorize it; reread each section when its step arrives)
- [ ] Watch a short CHIP-8 emulator demo video so you can see what you're building
- [x] Project folder: `CHIP-8-INTERPRETER-IN-C/` (one `.c` file to start, split later)


Reference : Cowgod's CHIP-8 Technical Reference, Langhoff's guide, Timendus `chip8-test-suite` ROMs.

- [x] **M1: Machine state + ROM loading.** (also: hex-dump the ROM once to see the bytes) 4KB RAM, V0-VF, I, PC, stack + SP, 2 timers, 64x32 display buffer, 16 keys. Load font sprites, load ROM at `0x200`. Learn: `struct`, `fopen`/`fread`, bounds check, `uint8_t`
  - [x] `struct chip8` (done)
  - [x] init: zero the struct, `pc = 0x200`, copy font into RAM (done, tested)
  - [x] load a ROM file into RAM at `0x200` (with a size check) (done, tested on IBM Logo)
  - [x] hex-dump the loaded ROM once to see the bytes (done)
- [ ] **M2: Fetch/decode/execute loop.** Read 2-byte opcode, advance PC, split into nibbles. Opcodes: `00E0`, `1NNN`, `6XNN`, `7XNN`, `ANNN`. Print every opcode as you execute it. Learn: `<<`, `|`, `&`, `>>`, `switch`
  - [ ] On paper first: mask + shift to get the first nibble, `X`, `Y`, `N`, `NN`, `NNN` out of an opcode (e.g. `0x6A1F`)
  - [ ] fetch: combine the 2 bytes at `pc` into one 16-bit opcode (high byte first)
  - [ ] advance `pc` by 2 (decide when, since jumps overwrite it)
  - [ ] decode: split the opcode into its fields
  - [ ] execute: `switch` on the first nibble for `00E0`, `1NNN`, `6XNN`, `7XNN`, `ANNN`
  - [ ] print each opcode as it runs; run it on the IBM Logo ROM (expect `00E0`, `A22A`, `600C`, `6108`, `D01F`)
- [ ] **M3: Display.** `DXYN` (XOR drawing, VF collision), render in the terminal (`.` and `*`/`O`, 2 chars per pixel; ANSI cursor-home to avoid flicker). SDL is optional, decide at M5 when input matters. Check: IBM logo test ROM shows up
- [ ] **M4: Remaining opcodes.** Subroutines, conditionals, `8XYn` arithmetic/bitwise, memory ops, BCD. Test ROMs after each group
- [ ] **M5: Input and timers.** Keypad mapping, 60Hz timers separate from CPU speed (~500-700 instr/sec). Play Pong
- [ ] **M6: Polish.** Debugger view (registers, current opcode), pause/step, ROM loader, speed control, quirks, README with GIF

---

## Decisions
- Machine state lives in `struct chip8`; display is indexed `display[x][y]` (x first); RAM is named `RAM`; constants are `#define`s.
- ROM starts at `P_C` (`0x200`); `pc` also starts there; font is stored at RAM offset 0 (5 bytes per digit, so a digit's sprite is at `digit * 5`).
- Same file for now; split into machine code (`.c`/`.h`) and frontend (`main.c`) later. Keep CPU logic free of graphics code.

## Deferred cleanup (known, deliberately postponed)
- `load_ROM`: `fclose` is skipped on the "too large" and "read error" returns; `ftell` returning `-1` isn't checked.
- `main` ignores `load_ROM`'s return value.
- Rename `P_C` (reads like "program counter", it's the program start address). Use it in `chip8_init` instead of the literal `0x200`.
- Remove the `argv` print test and the temporary buffer/RAM dump prints once no longer needed.
- Compile with `gcc -Wall -Wextra` and keep warnings at zero.

