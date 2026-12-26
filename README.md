# CHIP-8 Interpreter in C

A CHIP-8 interpreter written from scratch in C as a systems programming learning project. It runs directly in the Windows terminal with 60Hz timing, real-time keyboard polling, and support for the full standard CHIP-8 instruction set (excluding legacy `0nnn`).

## WHY?
I felt like it...
I found it a bit interesting and was curious about it.

## HOW I BUILT IT ?
I used AI as a guide, only pointing me toward concepts and only reviewing my code once I shared real compiler/test output. I wrote and debugged all the C code myself.

## What It Includes

- 4 KB RAM with built-in 4x5 hexadecimal fontset (`0`–`F`) at offset `0x000`
- 16 general-purpose 8-bit registers (`V0`–`VF`), index register (`I`), program counter (`pc`)
- 16-entry call stack and stack pointer (`sp`)
- Delay and sound timers ticking at 60Hz, decoupled from CPU speed (~10 instructions per 16 ms frame)
- 64x32 monochrome display rendered in the terminal with ANSI cursor-home redraw
- 16-key hexadecimal keypad input via Windows `GetAsyncKeyState`
- ROM loader with file-size bounds checking (loads programs at `0x200`)
- Standard CHIP-8 opcodes `00E0` through `Fx65` (including subroutines, conditionals, arithmetic/bitwise ops, random numbers, BCD, register dump/load, font lookup, timers, and blocking key release via `Fx0A`)

## Build and Run (Windows)

Requires MinGW-w64 / MSYS2 `gcc` (uses `<windows.h>` for keyboard input).

```powershell
gcc chip8.c -o run -Wall -Wextra
./run IBM_Logo.ch8
```
or Drag and drop a rom (open with) on the run.exe in file explorer.... 
## Controls

The 4x4 CHIP-8 keypad maps to the left side of a QWERTY keyboard:

| CHIP-8 Keypad | Keyboard |
| --- | --- |
| `1` `2` `3` `C` | `1` `2` `3` `4` |
| `4` `5` `6` `D` | `Q` `W` `E` `R` |
| `7` `8` `9` `E` | `A` `S` `D` `F` |
| `A` `0` `B` `F` | `Z` `X` `C` `V` |



## Test Results

Tested against classic ROMs and Timendus's `chip8-test-suite`:

- `IBM_Logo.ch8` — renders properly
- `Chip8_Picture.ch8` — renders properly
- `3-corax+.ch8` — passes
- `4-flags.ch8` — all flag and `VF` edge-case checks pass
- `5-quirks.ch8` — `MEMORY`, `SHIFTING`, and `JUMPING` pass
- `Pong.ch8` — playable in the terminal (a bit clunky since it runs in the terminal)

## Repository Files

- `chip8.c` — complete interpreter and terminal frontend
- `ROADMAP.md` — milestone tracker, design decisions, and deferred cleanup notes
- `opcodes.txt` — opcode reference checklist
- `fetch_code_practice.c` — early bitmask and nibble-extraction practice
- `my_notes.txt` — personal learning notes
- `sdl3demo.c` — early standalone SDL3 window experiment (maybe later 💀)
- `IBM_Logo.ch8`, `Chip8_Picture.ch8`, `3-corax+.ch8`, `4-flags.ch8`, `5-quirks.ch8` — test ROMs
- `ch8_programs/` — collection of additional CHIP-8 games and ROMs

## Known Limitations and Future Ideas

- Rendering is terminal-only (an SDL3 window experiment was started separately and deferred)
- Sound timer decrements at 60Hz, but no audio beep is wired up yet
- Three COSMAC VIP quirks from `5-quirks.ch8` are still unimplemented: `VF RESET` (`8xy1`–`8xy3`), `CLIPPING` (wrapping start position and clipping sprites past screen edges), and `DISP. WAIT`
- Minor cleanup deferred in `ROADMAP.md`: stack pointer bounds checks, closing file handles on early returns in `load_ROM`, checking `load_ROM`'s return value in `main`, and removing leftover debug prints

## References

- Cowgod's CHIP-8 Technical Reference
- Tobias V. Langhoff's Guide to Making a CHIP-8 Emulator
- Timendus `chip8-test-suite`
- CHIP-8 opcode reference (https://chip8.gulrak.net/reference/opcodes/)
- Additional game ROMs (https://github.com/netpro2k/Chip8/tree/master/games)
