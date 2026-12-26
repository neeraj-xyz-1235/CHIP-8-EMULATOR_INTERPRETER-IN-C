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
- [x] **M2: Fetch/decode/execute loop.** Read 2-byte opcode, advance PC, split into nibbles. Opcodes: `00E0`, `1nnn`, `6xnn`, `7xnn`, `Annn`. Print every opcode as you execute it. Learn: `<<`, `|`, `&`, `>>`, `switch`
  - [x] On paper first: mask + shift for first nibble, `x`, `y`, `n`, `nn`, `nnn` (`fetch_code_practice.c`)
  - [x] fetch: combine the 2 bytes at `pc` into one 16-bit opcode (high byte first), with a bounds guard
  - [x] advance `pc` by 2 inside fetch, before execute (so jumps aren't undone)
  - [x] decode: split the opcode into its fields
  - [x] execute: full `switch` skeleton (all groups, placeholders print "NOT IMPLEMENTED")
  - [x] `00E0`, `Annn`, `6xnn` written and verified on IBM Logo (I = 554, V0 = 12, V1 = 8, screen cleared)
  - [x] `7xnn`, `1nnn` written; IBM Logo only reaches them after `D01F`
  - [x] main loop: continuous loop with 60Hz display + throttled CPU (~10 instr/frame)
- [x] **M3: Display.** `Dxyn` (XOR drawing, VF collision), render in the terminal (`.` and `*`/`O`, 2 chars per pixel; ANSI cursor-home to avoid flicker). SDL is optional, decide at M5 when input matters. Check: IBM logo test ROM shows up
  - [x] Concepts: `x`/`y` are register numbers (draw at `V[x]`, `V[y]`); one sprite byte = one row of 8 pixels, leftmost bit = leftmost pixel; XOR (1 XOR 1 erases); `VF = 0` at start, `1` if any pixel erased
  - [x] Write `Dxyn`. Open question: `memcpy` can't spread one byte across 8 pixel cells, so how do you read each bit of a sprite byte?
  - [x] Print `display` as text and see IBM Logo + `Chip8_Picture.ch8` (switched to `#` / space + `\033[H` + cursor hide)
  - [ ] Later: what happens when a sprite goes past the screen edge (wrap the start position, clip the rest)
- [x] **M4: Remaining opcodes.** Subroutines (`2nnn`/`00EE`), conditionals (`3xnn`/`4xnn`/`5xy0`/`9xy0`), `8XYn` arithmetic/bitwise, `Bnnn`, `Cxnn`, memory/BCD/font ops (`Fx1E`/`Fx29`/`Fx33`/`Fx55`/`Fx65`). Verified on `3-corax+.ch8` and `4-flags.ch8` (all `✓`)
- [x] **M5: Input and timers.** Keypad mapping (`GetAsyncKeyState`, `Ex9E`/`ExA1`/`Fx0A`), 60Hz timers (`Fx07`/`Fx15`/`Fx18`) separate from CPU speed (~10 instr/frame). Verified on `5-quirks.ch8` (`MEMORY`/`SHIFTING`/`JUMPING` OK) and playable Pong in terminal
- [ ] **M6: Polish (optional / future).** Sound beep, optional SDL3 frontend (`sdl3demo.c` started), quirks (`VF RESET`, `CLIPPING`, `DISP. WAIT`), stack `sp` bounds checks, debugger view (registers, current opcode), pause/step, README with GIF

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

