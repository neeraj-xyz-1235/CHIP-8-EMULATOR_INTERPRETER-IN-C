# Roadmap: CHIP-8 Emulator in C

Goal: build a CHIP-8 emulator in C, as a learning + resume project.

Rules:
1. One step at a time. Don't start the next until the current one works.
2. One file per step. Commit after each step.
3. Start a new chat session by saying: "read ROADMAP.md and continue".

---

## Setup
- [ ] `gcc --version` works (MSYS2 / MinGW-w64)
- [ ] Read PRIMER.md once, top to bottom (don't try to memorize it; reread each section when its step arrives)
- [ ] Watch a short CHIP-8 emulator demo video so you can see what you're building
- [ ] Project folder: `chip8/` (one `.c` file to start, split later)


Reference : Cowgod's CHIP-8 Technical Reference, Langhoff's guide, Timendus `chip8-test-suite` ROMs.

- [ ] **M1: Machine state + ROM loading.** (also: hex-dump the ROM once to see the bytes) 4KB RAM, V0-VF, I, PC, stack + SP, 2 timers, 64x32 display buffer, 16 keys. Load font sprites, load ROM at `0x200`. Learn: `struct`, `fopen`/`fread`, bounds check, `uint8_t`
  - [x] `struct chip8` (done)
  - [x] init: zero the struct, `pc = 0x200`, copy font into RAM (done, tested)
  - [ ] load a ROM file into RAM at `0x200` (with a size check)
  - [ ] hex-dump the loaded ROM once to see the bytes
- [ ] **M2: Fetch/decode/execute loop.** Read 2-byte opcode, advance PC, split into nibbles. Opcodes: `00E0`, `1NNN`, `6XNN`, `7XNN`, `ANNN`. Print every opcode as you execute it. Learn: `<<`, `|`, `&`, `>>`, `switch`
- [ ] **M3: Display.** `DXYN` (XOR drawing, VF collision), render with SDL2. Check: IBM logo test ROM shows up
- [ ] **M4: Remaining opcodes.** Subroutines, conditionals, `8XYn` arithmetic/bitwise, memory ops, BCD. Test ROMs after each group
- [ ] **M5: Input and timers.** Keypad mapping, 60Hz timers separate from CPU speed (~500-700 instr/sec). Play Pong
- [ ] **M6: Polish.** Debugger view (registers, current opcode), pause/step, ROM loader, speed control, quirks, README with GIF

