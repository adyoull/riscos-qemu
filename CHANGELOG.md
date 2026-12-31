# Changelog

All the changes made to QEMU 10.2.0 and its libraries for RISC OS. The numbers in brackets are the files in `patches/`: (21) is `0021-...patch`.

## Not released yet

### Faster: Power Macs, mostly Mac OS X

- **Known pages and blocks are kept when a segment register changes or a page is invalidated** (97). Mac OS X does one or the other about 380,000 times while it starts, and each time QEMU forgot things that were wanted again at once. They're now only marked, and checked when they're next used. That takes page translations in a start-up from 15.9 million to about 2 million, and searches for blocks from 42 million to about 7 million. `QEMU$KeepLookups 0` turns it off.

Mac OS X 10.2 on a Pi 4, from Start to the Finder's window: 189 seconds, and 202 with it turned off, timed once each. Mac OS 9 and Age of Empires II run as before.

### Windows 98

Tried with Windows 98 Second Edition on a Pi 4: it logs on about 80 seconds after Start, Internet Explorer loads pages, the Populous demo plays with Direct3D, and Shut Down closes QEMU.

- **RISC3D GFX does 3D with DirectX 6**, the version that Windows 98 Second Edition has. The driver only knew DirectX 7's way of naming pictures, so Direct3D failed at once. It now numbers the textures itself, follows the picture that's drawn on through each flip, and passes on their palettes. For this, install the driver again from its disc. The card has room for 4096 palettes instead of 2048 (100).
- **The FreeDOS floppy installs Windows 98 so that it finds PCI cards** (`SETUP /P J`): the network card and RISC3D GFX. Without it Windows expects a kind of Plug and Play BIOS that QEMU's isn't. The guide says how to put right a Windows 98 that's installed already.
- **Stand by isn't offered any more** (99). It was the first choice in the Shut Down box, and left a black screen that nothing could wake.

### Fixed

- **A restored computer has the right colours** when its screen has 256 (98). They were all wrong until the program set them again.

## 10.2.0-riscos1-beta5 (31 December 2026)

Windows 98 works, and Mac OS X starts sooner. Replace `!QEMU` with the new one: your computers, their settings and their discs carry on as they are.

### Faster: Mac OS X on Power Macs

- **Programs and the system keep to their own set of known pages** (93). Mac OS X uses a program's memory settings and the kernel's in turn, and beta 4's two sets swapped places all the time, so much of the code was translated twice. That made Mac OS X slower on beta 4 than on beta 3.
- **Power Macs have 128 MB for translated code instead of 64** (94), as Mac OS X runs far more code than Mac OS 9. It applies to Macs you make, or save again, in Choices. If there isn't room for it, QEMU makes do with less instead of stopping.

Mac OS X 10.2 on a Pi 4, from Start to the Finder's window: about 300 seconds before, about 210 now, timed once each. Mac OS 9 starts as fast as before.

### Fixed

- **Windows 98 works** (95). Explorer stopped with an illegal operation at the last stage of Setup and each time Windows started, leaving an empty screen. QEMU keeps the addresses it has looked up when Windows reloads its page table (43), but it checked them too early: Windows 98 changes the table again before it uses it. They're now checked when they're used. Beta 4 can be made to work with `Set QEMU$KeepLookups 0` before starting it. Thanks to Doug Webb for the report.
- **The FreeDOS floppy can install Windows 98.** Setup overwrote FreeDOS's disc buffers after its Welcome screen, and damaged the hard disc. The floppy's DOS now stays out of high memory (`DOS=LOW`).

## 10.2.0-riscos1-beta4 (30 December 2026)

Power Macs start sooner, and games that draw in 256 colours run faster on them. Replace `!QEMU` with the new one: your computers, their settings and their discs carry on as they are.

### Faster: Power Macs

- **Changing task keeps what's known about memory** (86). Mac OS 9 switches between two sets of memory settings thousands of times in a start-up, one with its ROM and its 68000 emulator in place and one without. Each switch used to forget over a thousand pages, and all of the emulator's translated code had to be found again. Each set now keeps its own.
- **Loading and storing several registers at once** checks its address by a shorter way (87).
- **Games that draw in 256 colours by themselves** (88). QuickDraw converts each picture to the screen's colours, even when they're the same, and that was about two thirds of all the work in Age of Empires II. QEMU knows that loop now and does each row itself, with NEON. Only Mac OS 9.2.1's loop is known. `QEMU$PPCPixels 0` turns it off.
- **Reading and writing the other machine's memory** no longer calls a function for each word when the address is aligned (89). For PCs too.
- **The table of known pages stays small** when it's only ever emptied in part (90). Without this, 86 was slower on an ARMX6.

| | Beta 3 | Now |
|---|---|---|
| Pi 4, Age of Empires II, the town at the start, pictures a second | 25 | 36 |
| Pi 4, Quake III's timed demo, frames a second | 19.8 | 20.2 |
| Pi 4, Mac OS 9 to its complete desktop | 136 s | 119 s |
| ARMX6, the same | 353 s | 278 s |

Age of Empires II's gain is all from 88. The start-ups were timed once each.

### Fixed

- **A Mac could stop at a black screen after Restart** (91). If its keyboard or mouse had something to say at that very moment, the Mac was told so for ever after. It's a fault in QEMU's own interrupt controller, and beta 3 has it too.

### Known problems

- **Restart and Shut Down can do nothing in Mac OS 9 after its weekly Software Update check.** This isn't QEMU's doing. Apple's server now sends the check to a secure page that Mac OS 9 can't open, and Software Update then never quits. In the Software Update control panel, untick "Update software automatically". If it has happened already, use Reset on QEMU's menu.

### For testing

- `tests/openpic-reset.py` for 91, and `tests/ppc-pixels` for 88. The second needs a piece of your own Mac OS.

## 10.2.0-riscos1-beta3 (29 December 2026)

Power Macs as well as PCs, a graphics card of our own for 3D games on both, two faults put right on RISC OS on Linux, much better sound in DOS programs, and an easier way to change discs. Your PCs, their settings and their discs carry on as they are: replace `!QEMU` with the new one.

### New: a graphics card of our own, RISC3D GFX

- **RISC3D GFX** (49), a graphics card with Direct3D up to DirectX 7, for Windows 95. A game's triangles go to QEMU in whole buffers, with one instruction each, and are drawn with OpenGL on another core.

| Populous, village, frames a second | Raspberry Pi 4 | ARMX6 |
|---|---|---|
| RISC3D GFX | 27-28 | 4 |
| The 3dfx card | 20 | 3 |
| No 3D card | 27 | 4-5 |

- Its Windows driver is supplied: `!QEMU.Drivers.RISC3DGFX` is a floppy disc, which is in the PC's drive by itself when that card is chosen. The source is in `windows/risc3d-gfx`. All of its DirectDraw and Direct3D part is new; the rest is VMDISP9x's. The driver has the MIT licence.
- Choose it in Choices, as the card. A game that writes on the picture only moves the part it touches.
- The program needs 22300K for this, not 21700K.
- The drivers for Windows 9x and Mac OS 9 are downloads of their own too, `RISC3D-GFX-Windows9x.zip` and `RISC3D-GFX-MacOS9.zip`. They're the discs that are in `!QEMU`, and only work with this card.
- Not done: transforming and lighting (Direct3D does them), stencils, bump maps, compressed textures. It hasn't been tried in Windows 98.

### New: Power Macs, for Mac OS 9

- **A PowerPC processor makes the computer a Power Mac** (54). Choices offers the PowerPC 750 and 750CX (G3) and the 7400 and 7410 (G4) in the same menu as the PC's. The cards, discs and network card offered follow the processor, and `!QEMU` starts `qemu-ppc`, not `qemu-i386`.
- **Sound** (55), through the Mac's own Screamer chip and Mac OS 9's own driver. The registers follow Mark Cave-Ayland's `screamer.c`, and OpenBIOS has his patch to announce the chip (`openbios/`). Nothing is recorded. In Choices, "Sound Blaster 16" is now "Sound card".
- **Quicker jumps** (56). A PowerPC jump through a register took over 100 ARM instructions to find the next block; it's now done in the generated code, as patch 26 does for the PC. Mac OS 9 runs its older parts with a 68000 emulator, which does one for each instruction. 889 million were checked against the long way, with none wrong. `QEMU$FastJump 0` turns it off.

| Mac OS 9.2.1 on a Raspberry Pi 4 (G3, 256 MB), one run each | Before (56) | After |
|---|---|---|
| Menu bar, after switching on | 2 min 20 s or so | 1 min 40 s |
| Finished desktop | over 2 min 25 s | under 2 min |

- **Floating point in the ARM's own registers** (57), not in software: arithmetic, multiply and add in one, reciprocals, comparing, converting, and loads and stores of single precision. It's on while the Mac rounds to nearest and takes no traps. A result that isn't an ordinary number is worked out exactly, as before. The ARMX6's processor can't multiply and add in one step, so it takes two for single precision, and does double precision the old way. `QEMU$PPCFloat 0` turns it off, and `QEMU$FloatCheck 1` checks every result.

| Raspberry Pi 4 | Off | On |
|---|---|---|
| Graphing Calculator, a lit surface turning, pictures a second | 8.9 | 23.5 |
| ARM instructions to turn a point through a matrix and divide by its depth (counted, not timed) | 12,900 | 734 |

- **RISC3D GFX for the Mac** (58), our own card and driver. It gives Mac OS 9's 3D programs (those that use QuickDraw 3D RAVE) the computer's GPU: the Mac's processor only copies triangles into memory shared with the card, and two more cores turn them into OpenGL and draw. Choosing the card in Choices puts its driver's disc on the Mac's desktop: drag "RISC3D GFX" to the System Folder. RaveTest, on the same disc, shows and times each kind of drawing. The driver's source is in `macos/risc3d-gfx`, under the MIT licence.

| RaveTest on a Raspberry Pi 4 (MWC, one run each), pictures a second | Apple's renderer | RISC3D GFX |
|---|---|---|
| The picture with one of everything | 51.5 | 157.4 |
| 1000 textured triangles of 16 pixels | 22.2 | 150.2 |
| 5000 of 4 pixels | 12.0 | 110.2 |
| 100 of 200 pixels | 5.7 | 154.3 |

- The keyboard and pointer work, and the Windows key is Command. It needs patch 53: without that it stopped soon after its desktop appeared.
- **OpenGL for the Mac** (60): our own OpenGLLibrary, "RISC3D OpenGL" on the same disc. It has every name that Apple's has, and Apple's GLU library works with it. The Mac's processor only copies each call; turning, lighting and drawing are done by RISC OS's OpenGL, on the GPU with RISC3D. Drag it to the System Folder with the other; Apple's can stay, as Mac OS takes the newer. GLTest is the program that shows and times it.

| GLTest, pictures a second | Apple's OpenGL, PC test build | RISC3D OpenGL, PC test build | RISC3D OpenGL, Raspberry Pi 4 |
|---|---|---|---|
| A scene: textured floor in fog, a lit donut and a coloured one, see-through and flat things | 1.7 | 220 | 134 |
| Four lit and textured donuts, 20,480 triangles | 0.7 | 127 | 106 |
| 2,000 triangles, each corner a call | 21 | 435 | 106 |

- Restart works on a Mac (59). It stopped with a black screen: what Mac OS had set in the processor's address registers was still there after the reset.
- Restart, Shut Down (QEMU closes by itself) and the network have been tried on a Raspberry Pi 4 as well as the PC test build. The network needs no setting up in Mac OS 9.
- Age of Empires II Gold installs from its CD image and plays, on the PC test build.
- **The crash early in a Mac's start is fixed** (79, 85). It was about one start in ten or twenty on a Raspberry Pi 4. Mac OS 9's USB driver can't safely set up two devices at a time, and it found the keyboard and the mouse together. If an interrupt for one came in the middle of the driver's search for the other, it followed an empty pointer. A real Mac is fast enough for that hardly ever to happen. Now the mouse appears once the keyboard has been there for a second. With that search made slow on purpose 15 starts in 28 crashed before; none in 41 since, nor in 10 more that went on to the desktop.
  - That was only half of it: the crash came back once in about 17 starts on the Pi, as "Apple Audio Extension, illegal instruction" or "address error" at the first extension. Once Mac OS has loaded its USB extensions it sets up both again, and resets both sockets together to do so. A socket's reset now waits until nobody has spoken to the other's device for three seconds (85). With the search made slow on purpose, 6 replays of that stage in 24 crashed without it, and none of 65 with it, nor 8 whole starts. A wait of half a second wasn't enough. Starting takes no longer.
- **Forgetting less, finding blocks sooner** (72). Mac OS 9 invalidates a page at a time, up to 10,000 times a second while it starts, and QEMU forgot every address each time. It now forgets the pages a real processor would: 84,000 addresses to find again each second, not 715,000 (counted at the busiest part of a start, PC test build). Two blocks with the same place in the table of jumps no longer push each other out. On a Raspberry Pi 4 a G3's desktop was complete 2 min 8 s after switching on, where the build with (66) had just drawn its menu bar (one run each). Quake III is no faster for it. A billion jumps were checked, none wrong.
- The sound chip no longer writes to a command that has finished when the Mac stops it (73).
- **New disc... suggests 2000 MB for a Mac** (74), not 500.
- **Quake III is over a quarter faster** (75 to 77): 20.0 frames a second in its timed demo on a Raspberry Pi 4, where it was 15.0 to 15.6 with beta 3's sound changes and 17.4 without them; 19.7 in a second run. A profile taken on the Pi showed the Mac's processor standing still for 18.5% of its time, waiting for a lock that another part of QEMU held.
  - Changing the processor's state and taking exceptions no longer need that lock (75): 73,000 times a second before, 1,500 now (counted on the PC test build). With (76), 17.9 and 18.3 frames a second.
  - The screen is converted, and copied for the desktop, without it (76). That goes for a PC with the "std" card too; Cirrus is as it was.
  - Two instructions that Mac OS mixes sound with were worked out in software whenever their result was zero, 310,000 times a second (77). With it, 20.0 and 19.7. 600,000 random sums give the same as the exact way, with a Cortex-A15's instructions and a Cortex-A9's.
- **Shorter code for what programs do most** (62): shifts, compares and the branches after them, and asking for interrupts only where a loop comes through. Age of Empires II's own code takes 17% fewer ARM instructions for the same work (counted from two profiles, not timed). `QEMU$PPCShort 0` turns it off.
- **Changes of task cost less** (66). Mac OS 9 clears and rewrites its table of large memory areas each time, and QEMU forgot 32 pages or more for each write: about 9% of the processor's time in Quake III. It now only forgets what has changed.
- **Discs can be changed while a Mac is on** (61). A Mac says no when it's using the CD: drag its icon to the Trash inside the Mac, then choose the next from the menu, or drop it on the window. Tried on a Raspberry Pi 4. There's no floppy drive: a floppy's image goes in the CD drive.
- **Games tried on a Raspberry Pi 4** (Mac OS 9.2.1, G3):

| | Frames a second |
|---|---|
| Quake III Arena demo, its own timed demo, 640x480, before (62), two runs | 15.6, 15.8 |
| The same, with it, three runs | 15.5, 15.5, 16.8 |
| The same, with (66) too, two runs | 17.1, 17.2 |
| Age of Empires II Gold, 800x600, town, before (62) | about 12 |
| The same, over unexplored land | 16-21 |

- In that demo the Mac's processor never waits for the drawing, which takes about 14 ms a picture on other cores. So only a faster emulated processor would speed it up, not faster drawing.
- **On the ARMX6** a G3, and a G4 set up and started from Choices, both reach the desktop. It takes six to ten minutes (two runs).
- For testing: `tests/ppcf` in the patched QEMU puts odd and ordinary numbers through 36 kinds of calculation with it off and on. 180 million on each were the same. `tests/ppci` does so for shifts, compares and branches, with each part of (62).

### New: icons

- **A new icon,** a monitor with a gold Q. The pictures are Andrew Youll's; `art/mksprites.py` makes the sprites.
- **A computer that's on has a badge in its icon's corner** (82): x86 for a PC, or PPC for a Mac. Badges for ARM and 68000 computers are ready for when there are some (84).
- Choices has the icon without a badge, which goes away while a computer is on and comes back after the last one (83). A computer's icon has Choices... on its own menu.
- The Info box and interactive help now mention Power Macs (81).

### New: a question before the window closes

- **Closing the window asks first** (80). The close icon only hides the window, and the computer stays on; that's easy to take for switching it off. It now says so, and offers Hide window, Switch off or Cancel. QEMU closes by itself when the system is shut down from inside: checked with Windows 95 and Mac OS 9.2.1.

### Faster

- **Interrupts and far calls read the PC's memory a shorter way** (48): about 47 ARM instructions for each word, not 92. That should be worth about 2% in the Age of Empires games. It's worked out from a profile, not timed.
- **A quicker address check for the PC's stack** (46): four ARM instructions instead of six or seven. Measured with the same program, with it off and on:

| Frames a second | Raspberry Pi 4, off | On | ARMX6, off | On |
|---|---|---|---|---|
| Populous on the 3dfx card | 19.8 | 20.5 | 3.1 | 3.35 |
| Age of Empires II, town | 41-49 | 42-52 (no clear change) | 5.4 | 5.7 |

### Changing discs, and the start-up floppy

- **The window's menu has CD and Floppy** (61), in place of Eject. Each has Eject and the last eight images that were in the drive: choose one to put it in. As before, an image can be dropped on the window or the icon. The list is kept in `<Choices$Write>.QEMU.Recent`.
- **`FreeDOS-floppy.zip` starts Setup for you:** type `WIN95` or `WIN98`. For Windows 98 that adds `/NM`, as Setup otherwise says the PC has less than 16 MB of memory, however much it has: its check doesn't work with the floppy's memory driver, JEMMEX. Reported by Doug Webb. Tried as far as Setup's Welcome screen.
- It also has CuteMouse, for DOS programs that use a mouse: type `CTMOUSE`. Asked for by André Timmermans.

### New settings

- `QEMU$StackPage 0` turns that off (46).

### Faster, on slow computers most of all

| Impulse Tracker with a four-channel tune, ARMX6: times the sound ran dry | Before | After |
|---|---|---|
| In the window | 64 in 100 seconds | 1 in 120 seconds |
| Mostly full screen, before with (67) and (68) | 142 in 165 seconds | 4 in 135 seconds |

- **Programs that change their own code** (67). Impulse Tracker writes each channel's volume into the instructions that mix its sound, and FreeDOS's memory driver writes an interrupt's number before each call. QEMU translated the code again each time, 700 times a second, and every 10 to 25 seconds threw away all it had translated. Now a write of what's there already changes nothing, and a number that keeps changing is read from memory when the code runs. Impulse Tracker's code is no longer translated again at all.
- **Sound has a thread of its own** (69), so the PC doesn't wait while RISC OS is busy with a picture. After a hold-up the queue is filled before the sound goes on (68): on the ARMX6 one hold-up had started a run of gaps.
- **QEMU's main loop is woken without calls to RISC OS** (70). They could wait for a whole picture, 57 ms in full screen on the ARMX6.
- **The PC's picture is made only as often as it can be shown** (71), not always 60 times a second, and slow graphics processors leave the desktop some time. The ARMX6 shows 33 pictures a second in the window, not 29.

### Fixed

- **Red and blue were swapped on RISC OS on Linux with a GPU,** in 16 million colours (50). Patch 39 only put it right without one. Until then, use a screen of 32 thousand colours. Reported by Chris Gransden, on a Windows Dev Kit 2023. Not yet run there.
- **QEMU's window came and went at once on RISC OS on Linux with MWC,** on a Windows Dev Kit 2023. UnixLib took the processor's word for which mode it was in, which isn't dependable there, so the program's own core could go on without UnixLib's lock, and two threads mixed up their return addresses. Put right in UnixLib 5.0.3.20; this is built with 5.0.3.21. NativeSupport 0.57 should also cure it for beta 2. Found from Chris Gransden's log. Not yet run there. Until then, `Set QEMU$MWC 0`.
- **A PC started from the command line without `-nic` stopped with "failed to find romfile"** (51). Its network card's boot ROM isn't supplied, and is only for starting from a network. Reported by the RISC OS on Linux project.
- **A program could stop QEMU with an "Illegal instruction"** (53). Where the code made for an addition or subtraction knew the carry in advance, it set the flag with an instruction programs aren't allowed. This is QEMU's own fault, on every 32-bit ARM. Mac OS 9 showed it. We haven't seen it with a PC.
- **The desktop's clock stood still, and menus didn't open, while a PC ran DOS** on the ARMX6 (65). QEMU asks to be served first when its other cores need something, and this PC kept it asking. It now lets the rest of the desktop have a turn every fiftieth of a second. Windows 95 didn't show it. The pointer is also given back if another program takes the input focus.
- **Sound clicked in DOS programs that fill a small buffer as it plays,** such as Impulse Tracker (63). The Sound Blaster 16 read as much as there was room for, before the program had been told that it could fill the next part. It now waits for each interrupt to be seen. A four-channel tune had about ten clicks a second and now has none, on a PC build of QEMU. This is QEMU's own fault. Reported by André Timmermans.
- **"No valid state has been set": no disc found when switched on** (78). QEMU resets the disc's controller when its main loop gets round to it. If that was late, the reset wiped out what the Mac did next. It's done at once now. With the main loop made late on purpose 6 starts in 31 failed that way, and none in 25 after. QEMU 10.2.0 itself has the fault, so a PC has it too, though I haven't seen one fail.
- QEMU for computers other than ARM builds again: patch 46 left it unable to link (47).

### Known problems

Beta 1's and beta 2's lists below still stand, with these changes:

- **Another crash early in a Mac's start**, seen once in some hundreds on the PC test build, with USB turned off. Its cause isn't known.
- **Once in 27 starts on a Raspberry Pi 4 the Mac stopped at OpenBIOS's yellow screen**, its processor busy and the rest of QEMU idle. It hasn't happened again, and the cause isn't known.
- Age of Empires II's opening film is black, with its sound. Quake III takes nearly two minutes to load a level.
- Not done: Glide programs on the Mac, and the parts of OpenGL listed in `macos/risc3d-gfx/README.md`. Mac OS X hasn't been tried.
- The G4s from the 7450 on stick at the end of "Starting Up", and the 603e and 604e show nothing, so they aren't offered.
- **Windows 98 has been started,** by Chris Gransden, from a disc image made with DOSBox. We've only tried its Setup, as far as the Welcome screen.
- **On the ARMX6, QEMU stopped in 3 of 5 runs** of Populous with the new card, after 45 to 85 seconds, and then in none of the next two. The registers pointed to the machine rather than QEMU, but that isn't proved. The Raspberry Pi 4 had no crash.

### For testing

- `tests/paging` also changes the page the stack is on (46), and `stk.c` there tries interrupts, far calls and segment loads with the stack over a page's edge (48).
- `windows/risc3d-gfx/tests`: programs for Windows that draw one of everything (49).
- `tests/smc`: a program that keeps changing the code it runs, against its own idea of what the code does (67). 12 million runs on a PC build and 240,000 on ARM builds were right.

## 10.2.0-riscos1-beta2 (26 December 2026)

Faster, two faults fixed, and a new icon. Your PCs, their settings and their discs carry on as they are: replace `!QEMU` with the new one. If you copy it over the old one, delete `!Sprites22` from it.

### Faster

| Frames a second | Raspberry Pi 4, beta 1 | Beta 2 | ARMX6, beta 1 | Beta 2 |
|---|---|---|---|---|
| Age of Empires, battle | 50-54 | 48-65 | 6-9 | 5-9 |
| Age of Empires II, town | 35-39 | 39-47 | 5 | 5 |
| Populous, village | 20 | 27 | 3 | 4-5 |
| Populous on the 3dfx card | 15 | 19 | 2 | 3 |

Beta 1 was measured with MWC 1.20, beta 2 with 1.24. The two Age of Empires games are about the same on the ARMX6: something other than the emulated processor holds them back there. In the list below, each figure compares with the change before it.

- **Shorter code for memory accesses and jumps** (40). On a Raspberry Pi 4, Age of Empires II's town draws about 10% more frames, and Age of Empires' battle about 2%.
  - A memory access near the one before uses its address check again.
  - Fewer blocks stop to ask whether an interrupt is waiting.
  - A block of code goes on past a forward jump.
  - Returns and other indirect jumps find their next block sooner, most of all in programs that change the floating-point mode.
- **The 3dfx card's work is shared with another core** (41). Populous's Direct3D version draws about 10% more frames on a Raspberry Pi 4.
  - With four cores or more, writes to the card's registers go in a queue, and another core works out the triangles.
  - A game that reads the picture under its pointer waits less for the graphics processor.
- **Floating point takes less code** (42): a multiply from memory went from 28 ARM instructions to 20, a load from 26 to 14. Populous's Direct3D version, whose music is decoded in floating point, draws about 8% more frames on a Raspberry Pi 4, and about 20% more on the ARMX6.
- **Windows' page table reloads cost much less** (43). Windows 95 reloads its page table about 40 times a second, nearly always the one it has. QEMU forgot every address and block it had looked up each time; now it keeps those that are still right. The tables they are in are larger too.
  - Age of Empires II's town draws about 12 to 25% more frames on a Raspberry Pi 4, and Populous's Direct3D version about 5%.
  - On the ARMX6, Populous's Direct3D version draws about 15% more, and the town is unchanged.

### Fixed

The first two were found by running beta 1 on RISC OS on Linux (RISC OS 5.31-50), in an emulator with no graphics processor.

- **Red and blue were swapped in the PC's window** (39), when it was drawn with neither the graphics processor nor a video overlay and was exactly the PC's own size. riscos-mesa copies the picture without changing its colour order there; QEMU now gives it the screen's.
- **"That file doesn't start !QEMU" when a disc image was dropped on the Choices window** (39), if the image had no RISC OS type and so showed as Text. Text and Obey files of 160 KB or more are now taken as discs.
- **The large icon** was in `!Sprites22`, which ordinary screens use. It's now in `!Sprites11`, for high resolution ones.

### Changed

- **A new icon:** a monitor with a glowing chip, with soft edges. It's a little wider than the old one, and the icon bar gives an icon the room its sprite needs (45).
- **Built with UnixLib 5.0.3.19** (42). QEMU asks it how many other cores there are. That version and the one before it also fix rare faults that could stop the desktop, or leave a program waiting for ever for a thread on another core. None is known to have happened with QEMU.
- **About 2.5 MB more memory** is used while a PC runs Windows, for the larger tables (43).
- **The user guide, `!Help` and README** have beta 2's figures (44: the version in "About this program").

### New settings

System variables, for finding out what a change does. Set to 0, each turns one thing off.

| Variable | What it turns off |
|---|---|
| `QEMU$TLBReuse` | using an address check again (40) |
| `QEMU$AskSeldom` | asking about interrupts less often (40) |
| `QEMU$SideExits` | going on past a forward jump (40) |
| `QEMU$VoodooQueue` | the 3dfx card's queue (41); 1 turns it on with fewer than four cores |
| `QEMU$KeepLookups` | keeping addresses and blocks (43); 2 checks everything that is kept, slowly |

### For testing

- `tests/paging`: a program that keeps rearranging its page tables, and checks reads, writes and calls after each change.
- `tests/x87f`: random programs of memory accesses and jumps against QEMU's own answers (`genb.py`, `runb.sh`), and floating point that faults half way (`genf.py`, `runf.sh`).
- `tests/voodoo-tests/qt3.py`: random 3D scenes over several pictures, with the queue on and off.
- `tests/profile`: where the time goes by the clock and by the frame (`fix.py`), unread stores and mispredicted jumps (`fx.c`), a cache model (`cs.c`), and the ARMX6's own counters (`pmu`).

### Known problems

Beta 1's list below still stands, with one addition:

- **On one core (without MWC) the sound breaks up.** Beta 1 did this too, but its notes didn't say so.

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
- Sound is output only. On one core (without MWC) it breaks up; found after beta 1 came out.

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

Between beta 1 and beta 2 there were four more on 26 December, tests 2 to 5, each adding one of patches 40 to 43.
