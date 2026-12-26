# Changelog

All the changes made to QEMU 10.2.0 and its libraries for RISC OS. The numbers in brackets are the files in `patches/`: (21) is `0021-...patch`.

## 10.2.0-riscos1-beta2 (26 December 2026)

Faster, two faults fixed, and a new icon. Your PCs, their settings and their discs carry on as they are: replace `!QEMU` with the new one. If you find `!Sprites22` in it, delete that.

| Frames a second | Raspberry Pi 4, beta 1 | Beta 2 | ARMX6, beta 1 | Beta 2 |
|---|---|---|---|---|
| Age of Empires, battle | 50-54 | 48-65 | 6-9 | 5-9 |
| Age of Empires II, town | 35-39 | 39-47 | 5 | 5 |
| Populous, village | 20 | 27 | 3 | 4-5 |
| Populous on the 3dfx card | 15 | 19 | 2 | 3 |

The ARMX6's two Ages are about the same as before: something other than the emulated processor holds them back there. Not yet looked into.

- **Faster** (40), by shorter code for the emulated processor. On a Raspberry Pi 4 a town in Age of Empires II draws about 10% more frames (36 to 41 a second at its best), and Age of Empires' battle about 2%.
  - A memory access near the one before uses its address check again.
  - Fewer blocks stop to ask whether an interrupt is waiting.
  - A block of code goes on past a forward jump.
  - Returns and other indirect jumps find their next block sooner, most of all in programs that change the floating-point mode.
  - `QEMU$TLBReuse`, `QEMU$AskSeldom` and `QEMU$SideExits`, set to 0, turn the first three off.
- **The 3dfx card is about 10% faster** (41): Populous's Direct3D version draws 17 frames a second on a Raspberry Pi 4, from 15.4.
  - With four cores or more, the card's registers are written to a queue and another core works out the triangles. `QEMU$VoodooQueue 0` turns it off.
  - A game that reads the picture under its pointer waits less for the graphics processor.
- **Floating point takes less code** (42): a multiply from memory went from 28 ARM instructions to 20, a load from 26 to 14. Populous's Direct3D version, whose music is decoded in floating point, now draws 18 frames a second on a Raspberry Pi 4 (17 before this change) and about 3 on the ARMX6 (2.4 before).
- **Windows' page table reloads cost much less** (43). Windows 95 reloads its page table about 40 times a second, nearly always the one it has; QEMU then forgot every address and block it had looked up. Now it keeps those that are still right.
  - Age of Empires II's town draws about 12 to 25% more frames on a Raspberry Pi 4, and Populous's Direct3D version about 5% more (19 a second).
  - On the ARMX6 Populous draws 3.4 a second, from 3; the town is unchanged at 5.
  - `QEMU$KeepLookups 0` turns it off.
- **Built with UnixLib 5.0.3.19,** which QEMU asks how many other cores there are.
- **A new icon,** with a soft edge, and a sharp one for high resolution screens.

Two faults found by running beta 1 on RISC OS on Linux (RISC OS 5.31-50), in an emulator with no graphics processor:

- **Fixed: red and blue swapped in the PC's window** (39), when it's drawn with neither the graphics processor nor a video overlay and is exactly the PC's own size. riscos-mesa copies the picture without changing its colour order there; QEMU now gives it the screen's.
- **Fixed: "That file doesn't start !QEMU" when a disc image was dropped on the Choices window** (39), if the image had no RISC OS type and so showed as Text. For beta 1, set the image's type to Data.

## 10.2.0-riscos1-beta1 (25 December 2026)

The first public version. "Changed" and "fixed" below mean compared with QEMU 10.2.0 itself, unless they say otherwise.

### The application

- **Choices window** (33). Set up as many PCs as you like: New, Copy, Delete, Save, Start.
  - Settings: processor (486 to Pentium III), memory, start from, graphics card, size, full screen, 3dfx card, sound and its queue, network card, two hard discs, CD, floppy, other cores, fast floating point, and any of QEMU's own options.
  - Each PC is one text file in `<Choices$Write>.QEMU.Machines`. `!QEMU @Name` in an Obey file starts it.
  - "New disc..." makes an empty qcow2 hard disc image.
  - A start file from an earlier test, dropped on the window, becomes a PC in the list.
- **A window for each PC** (6), with its own icon bar icon.
  - Select gives the PC the pointer; Menu gives it back.
  - Sizes: to fit, 100%, 150% and 200%. Shift-F11 is full screen, so Alt-Return reaches the PC (36).
  - The window's menu: Full screen, Size, Eject, Send Ctrl-Alt-Delete, Pause, Press power button, Reset, Switch off.
  - Closing the window hides it, and the PC keeps running.
- **CDs and floppies** can be dropped on a running PC, and ejected (33).
- **Menus by the Style Guide,** an "About this program" box, interactive help, and a user guide with pictures on the icon bar menu (36). It goes through installing Windows 95 from its CD, which was done on a Raspberry Pi 4.
- **Errors are explained:** a box gives the reason when a PC can't start (33). Each run has a log in `<Wimp$ScrapDir>.qemulog`.
- **If QEMU doesn't answer to Quit,** choosing it again after five seconds ends it (32).

### Windows 95

- **Runs unchanged on a fast processor** (34). Windows times itself with an empty `LOOP`, and stops with "Windows protection error" if that's too quick. It now takes 20 billionths of a second a turn at the start of a delay. `QEMU$LoopTime` changes that.
- **The clock keeps time in programs that ask for 1,000 ticks a second** (29, 30). Late ticks were merged into one, so Age of Empires ran at 70% speed. They're now counted, and handed over no faster than Windows can take them.
- **The clock is set from RISC OS's** when the PC starts.
- **The right time after 21:51.** SeaBIOS's sum overflowed, and the PC started 2 hours 10 minutes fast. Corrected in `seabios/`, and in the BIOS supplied (33).

### Graphics

- **The window is drawn by the graphics processor,** through riscos-mesa's EGL and RISC3D (6).
- **An emulated 3dfx Voodoo card,** `-device voodoo` (31, 32). Works with 3dfx's Windows 95 driver, version 3.01.00, and Direct3D.
  - The registers and software drawing are Aaron Giles's, from MAME by way of DOSBox-X. The PCI card and the OpenGL drawing are new.
  - OpenGL draws on a thread of its own, with shaders made from the card's colour settings. `gl=off` draws in software; `two-tmus=off` leaves one texture unit.
  - Fixed in the DOSBox-X code: a texture's address was sometimes never set, which made it black.
  - The card can be in a saved machine, except for its depth buffer.
- **Cirrus: screen copies go a line at a time,** not a byte (25).
- **The window always shows the last picture** (38). It could be left one behind when the PC stopped drawing: half a word, or a clock without its "PM".

### Sound and network

- **Sound driver,** `-audiodev riscos`, through SharedSoundBuffer and StreamManager (7). Up to 120 ms is queued; `out.buffer-length` changes that. Without the modules the PC runs silently.
- **NEON mixes the sound** and reads back the 3dfx card's pictures (33). `QEMU$NEON 0` turns it off.
- **Networking** by QEMU's user mode (libslirp). Name servers come from `Inet$Resolvers`. Sockets are looked at every millisecond while they're busy (19).

### Discs

- **Images open for writing from the start** (2). RISC OS won't reopen a file for writing, as QEMU normally does.
- **A 16 MB read cache,** in 64 KB blocks (5). File lengths are remembered too (33).
- **Small writes wait in memory for up to a second** (17). Windows makes 4,600 of them as it starts. A flush, or closing the disc, writes them at once; a power cut can lose the last second. `QEMU$DiscDelay` changes the time, and 0 turns it off.
- **Discs read by programmed I/O** (`REP INS`), as Windows 95 does, take a block in one go (12).

### Processor cores

- **With MWC, nearly everything but the window itself runs on other cores:** the emulated processor (1), the main loop with its devices and timers (4), the disc threads (3, 6) and the 3dfx card (31).
- **No stalls beside a busy desktop** (37). One housekeeping thread, `call_rcu`, was still on the desktop's core and could hold up the rest for 10 seconds at a time, with a web browser open for example.
- **Works on one core** (34). Threads give way to each other, and disc reads are done on the spot: on a Raspberry Pi 4 Windows 95 starts in 25 seconds, not 4 minutes. `QEMU$MWC 0` chooses this.
- **Precise waits** (5). UnixLib's `poll` made the PC's clock ticks late, which stopped Windows from starting.

### Speed of the emulated processor

- **Floating point uses the ARM's VFP** (21) when the program works in single or double precision and rounds to nearest. Test loops ran 3 to 4.5 times as fast on a Raspberry Pi 4. Anything unusual goes to exact code, so the answers are the same. `QEMU$X87 0` turns it off.
- **The other floating point has quick paths** for ordinary numbers (11), and division uses the host's where the answer can't differ (18).
- **MMX and floating point in drivers** go on in one block of code, not a block for each instruction (33).
- **NEON and integer division are found and used** (20). QEMU asks in a way UnixLib doesn't answer, so it used neither.
- **Memory accesses:**
  - unaligned ones are done in the generated code (10). RISC OS traps the ARM's own (1);
  - fewer memory barriers with one emulated processor, and none in ordinary programs (22);
  - shorter paths for QEMU's own reads and writes of the PC's memory (13).
- **Writes beside code** are checked against a map of where the code is (8, 13). They took over 40% of the time as Windows started.
- **Finding the next block of code** happens in generated code (26), and removing one no longer empties the lookup tables (16).
- **Less code, closer together:** shared slow paths make blocks 40% smaller (27), and a kernel's code is no longer translated again for each floating point state, or after an `IRET` that left the resume flag set (28).
- **Thread-local variables are cached** (9). On RISC OS each use was a function call.
- MPX's registers are left out of 32-bit PCs (12).

### Fixed in the emulated processor

- `FIADD` and the other instructions that take an integer rounded it to the precision set. A real processor uses all of it (21).

### Fitting RISC OS

- RISC OS is a system QEMU's build knows, with its own coroutines, and stand-ins for what UnixLib lacks (1).
- The PC's memory starts as zeroes, as QEMU promises (14).
- Screens are kept in memory (23). QEMU's way left a file in Scrap for every change of screen size.
- The pointer is freed if QEMU gives up while the PC has it (24).
- With another window over ours, the PC's clicks and the Menu press went to that window. Now ours comes to the front, and Menu always frees the pointer (35).
- Escape in a question means Cancel. The Wimp has it choose the leftmost button (36).
- `QEMU$...` settings are read once and kept (34), as UnixLib's `getenv` frees its last answer.
- The 3dfx card stops drawing before the window closes OpenGL, which had crashed on quitting (32).

### Libraries

- **libslirp 4.7.0** (Ubuntu's, with its security patch): `Inet$Resolvers`.
- **GLib 2.80.0,** from riscos-gtk: RISC OS file names, no Unix mounts or groups, and Ubuntu's security fixes (CVE-2024-34397, 2024-52533, 2025-3360, 2025-4373, 2025-6052, 2025-7039, 2025-13601, 2025-14087, 2026-0988, 2026-1484, 2026-1485, 2026-1489).
- **zlib 1.3.1,** from riscos-gtk: NEON for checksums and copying, and Ubuntu's security fixes (CVE-2026-27171, 2026-85091).
- **pixman 0.42.2,** from riscos-gtk: finds NEON on RISC OS.
- **SeaBIOS 1.17.0:** the clock, above.

### For testing

- `QEMU$Shots` takes timed screenshots of the PC and then quits (3). The log can say what the discs read and how long the processor was idle (15).
- `QEMU$JumpCheck 1` checks each quick lookup the long way, and `QEMU$FastJump 0` turns them off (26). `QEMU$VoodooTimes 1` logs the 3dfx card's timings (31).
- `tests/` has the floating point, disc, 3dfx and profiling tests.

### Known problems

- Only Windows 95 has been used in earnest. Windows 98 hasn't been tried.
- A newly installed Windows 95 doesn't find the network card until its "Plug and Play BIOS" is changed to "PCI bus": see Chapter 5 of the user guide.
- Windows 95's Setup couldn't make a startup disk.
- The ARMX6 is too slow for games such as Age of Empires.
- Direct3D has only been tried with Populous: The Beginning, which is faster without the 3dfx card.
- Windows once stopped at "Please wait while your computer shuts down". The cause isn't known.
- 64-bit PCs can't run: QEMU doesn't allow them on a 32-bit computer.
- Sound is output only, and breaks up on one core (without MWC).

## Test versions (23 and 24 December 2026, not published)

| Version | What was new |
|---|---|
| Test 1 | Windows 95 in a desktop window |
| Test 2 | Sound |
| Test 3 | First speed work: Windows 95 ready in 30 seconds, was 56 |
| Test 4 | Networking |
| Test 5 | Floating point on the VFP, fewer memory barriers |
| Test 6 | No more files left in Scrap; the pointer is freed if QEMU gives up |
| Test 7 | More speed work: Age of Empires' battle 1.6 times as fast on a Raspberry Pi 4. The PC's timer keeps time |
| Test 8 | Fixed test 7's timer, which could restart Windows after a short pause |
| Test 9 | The 3dfx card |
| Test 10 | The card works with 3dfx's driver and Direct3D; no crash on quitting |
| Test 11 | Choices window, discs dropped on a running PC, the clock after 21:51, NEON |
