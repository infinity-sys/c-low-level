# E14 · Object Files and Symbols: nm, readelf and the ELF Format

Video: https://youtu.be/sFjQ1-Q5NHY

```sh
make answers-asm  # E13 answers: wait_ready reloads the volatile register, request_stop is one xchg
make run          # gcc -c counter.c main.c, file (ELF 64-bit relocatable), link, ./prog
make header       # readelf -h counter.o: magic 7f 45 4c 46, ELF64, REL, entry point 0x0
make sections     # readelf -S counter.o: .text, .data, .bss (NOBITS), .rodata, .symtab ...
make nm           # nm counter.o (T D B R b r U) and nm main.o (three U's)
make reloc        # objdump -dr main.o: five relocations (PLT32 / PC32)
make link         # nm prog: real addresses; main calls bump directly, printf through the PLT
make undef        # link main.o alone: undefined reference to bump and count (expected to fail)
make multi        # dup.c defines count again: multiple definition of count (expected to fail)
```

Linux and WSL2: as is (GCC and GNU Binutils). Addresses after the link depend on your toolchain version.
macOS: the native format is Mach-O, not ELF (nm works, readelf does not); for the exact output in the
video use Docker `--platform linux/amd64` with Debian 13.

Measured environment (versions.txt): Debian 13 (trixie), x86-64, GCC 14.2.0 (Debian 14.2.0-19), GNU Binutils 2.44.

## E13 answers (answers.c)

| Variable | Answer | -O2 machine code |
|---|---|---|
| 1) serial port status register, read in a loop | `volatile` | `wait_ready`: `mov eax,DWORD PTR ds:0x40001000` / `test al,0x1` / `je` back to the load |
| 2) `bool stop` shared by two threads | `_Atomic` (`atomic_bool`) | `request_stop`: `xchg BYTE PTR [rip+0x0],al` (atomic, full barrier) |
| 3) tick counter changed by a timer interrupt | `volatile` | `timer_isr`: load, `add eax,0x1`, store |
| 4) table of 256 values that never changes | `const` | `lookup`: `lea` + `movzx`; `nm` shows `R table` (read-only data) |

On a small microcontroller, if the tick counter is wider than one load, read it in main with that interrupt switched off.

## What the episode shows (real output, GCC 14.2.0, Binutils 2.44)

| Command | Result |
|---|---|
| `gcc -O2 -Wall -c counter.c main.c` + `file` | both `ELF 64-bit LSB relocatable, x86-64` |
| `./prog` | `hi 7 (call 1)`, `hi 10 (call 2)`, `count = 10` |
| `readelf -h counter.o` | magic `7f 45 4c 46`, ELF64, little endian, `REL`, entry point `0x0` |
| `readelf -S -W counter.o` | `.text` 56 bytes, `.data` 4, `.bss` 8 (NOBITS), `.rodata.str1.1` 17, `.rodata` 3 |
| `nm counter.o` | `T bump`, `b calls`, `D count`, `R greeting`, `U printf`, `B total`, `r .LC0` |
| `nm main.o` | `T main`, `U bump`, `U count`, `U printf` |
| `objdump -dr main.o` | 5 relocations: `R_X86_64_PLT32 bump-0x4` (x2), `R_X86_64_PC32 count-0x4`, `R_X86_64_PC32 .LC0-0x4`, `R_X86_64_PLT32 printf-0x4` |
| after the link | `bump` 0x1180, `main` 0x1050, `count` 0x4018; `call 1180 <bump>`, `call 1030 <printf@plt>` |
| `gcc main.o` | `undefined reference to 'bump'` (twice) and `'count'` |
| `gcc counter.o main.o dup.o` | `multiple definition of 'count'` |

nm letters: uppercase = global, lowercase = local (static); T text, D data, B bss, R read-only data, U undefined.

## Your turn: which nm letter? (solutions in E15)

`quiz.c` is compiled with `gcc -O2 -c quiz.c`; `check` uses all four variables. Predict the letter
`nm quiz.o` prints for each name, and give the reason:

1. `static int hits = 3;`
2. `int limit;`
3. `const int max_len = 64;`
4. `extern int verbose;`
5. `int check(int x)`
