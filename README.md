# QEMU for RISC OS

[QEMU](https://www.qemu.org) 10.2.0, the open-source PC emulator, for RISC OS 5. It runs Windows 95 and its games in a window on the desktop.

![Windows 95 in a window](docs/guide/images/windows95.png)

**Status: 10.2.0-riscos1 beta 2.** Tried on a Raspberry Pi 4 and an ARMX6, mostly with Windows 95.

## What it does

- **PCs from a 486 to a Pentium III,** as many as you like, set up in a Choices window.
- **Windows 95 unchanged:** no "Windows protection error" on a fast processor, and no patch needed.
- **Uses the other cores:** with [MWC](https://github.com/adyoull/riscos-mwc) the PC runs beside the desktop. It works on one core too.
- **Graphics** through [RISC3D](https://github.com/adyoull/riscos-risc3d), and a graphics card of our own for Direct3D games, RISC3D GFX, with its Windows 95 driver. There's an emulated 3dfx Voodoo card too.
- **Sound** (Sound Blaster 16), **networking,** and CDs and floppies dropped on the window.

No operating system is supplied: you need your own.

## Speed

Beta 2 with Windows 95, MWC 1.24 and RISC3D. Games are in frames a second, with beta 1's figure in brackets where it has changed.

| | Raspberry Pi 4 | ARMX6 |
|---|---|---|
| Windows 95 ready to use | 26 seconds | about a minute |
| Age of Empires, battle, 800x600 | 48-65 (50-54) | 5-9 |
| Age of Empires II, town, 1024x768 | 39-47 (35-39) | 5 |
| Populous: The Beginning, 640x480 | 27 (20) | 4-5 (3) |
| Populous, Direct3D on RISC3D GFX (since beta 2) | 27-28 | 4 |
| Populous, Direct3D on the 3dfx card | 19 (15) | 3 (2) |

## Requirements

- RISC OS 5.
- `!SharedLibs` and `!MesaLibs` 20.3.5-36 or later, from PackMan.
- Recommended: RISC3D, and MWC: 1.18 or later works, and the newest is best.
- For sound: StreamManager and SharedSoundBuffer, John Duffell's freeware, in ssb.zip on the [!RDPClient page](https://orac.co.uk/software/rdpclient/rdpclient.html).

## Changes

Everything changed in QEMU and its libraries is listed in [CHANGELOG.md](CHANGELOG.md).

## Installing Windows 95

It installs from its own CD: see Chapter 5 of the user guide. Most Windows 95 CDs can't start a PC, so each release has a FreeDOS start-up floppy, `FreeDOS-floppy.zip`.

## User guide

[docs/guide/index.html](docs/guide/index.html). It's in the application too, on the icon bar menu.

## What's here

| | |
|---|---|
| `patches/` | the port: 50 patches on QEMU v10.2.0 |
| `app/!QEMU` | the application, without its two programs and the guide |
| `docs/guide/` | the user guide; `art/guide.py` makes it |
| `windows/risc3d-gfx/` | the RISC3D GFX card's Windows driver |
| `seabios/` | one correction to SeaBIOS 1.17.0 (the clock was wrong after 21:51), and the configuration |
| `slirp/`, `glib-patches/` | changes to libslirp 4.7.0, GLib 2.80.0, pixman 0.42.2 and zlib 1.3.1 |
| `unixlib-patches/` | a change to UnixLib 5.0.3.19 that RISC OS on Linux with MWC needs, until a UnixLib release has it |
| `build/`, `tests/`, `art/` | build scripts, tests and profiling tools, icons |

Each release has the **complete source** as `qemu-...-source.tar.xz`, with QEMU and everything it needs.

## Building

You need [riscos-crossdev](https://github.com/adyoull/riscos-crossdev) with [UnixLib](https://github.com/adyoull/riscos-unixlib) 5.0.3.19 or later, [riscos-mesa](https://github.com/adyoull/riscos-mesa)'s devkit, and GLib, pixman, PCRE2 and libintl as [riscos-gtk](https://github.com/adyoull/riscos-gtk) builds them. The scripts expect QEMU in `/work/q-v10.2.0`; change the paths in them to yours.

```
git clone --branch v10.2.0 https://gitlab.com/qemu-project/qemu.git q-v10.2.0
cd q-v10.2.0
git am ../riscos-qemu/patches/*.patch
```

The RISC3D GFX driver's disc is already in `app/!QEMU/Drivers`; `windows/risc3d-gfx/mk.sh` makes it.

Then run `build/cfgm.sh`, `ninja qemu-system-i386`, and `build/front.sh` for the Choices window. Strip the program and name it `qemu-i386`, type &E1F.

## Problems

Please open an issue, and attach `<Wimp$ScrapDir>.qemulog`.

## Licence and credits

GPL version 2, as QEMU: see `LICENSE`, and `app/!QEMU/Licences` for the rest. QEMU is by Fabrice Bellard and the QEMU team. The 3dfx card's emulation is based on Aaron Giles's, from MAME by way of DOSBox-X. The RISC3D GFX card's Windows driver has the MIT licence, with Jaroslav Hensl's VMDISP9x and Michal Necasek's BOXV9x in it.

I've used AI to help with this. The code, build scripts and documentation were written with Anthropic's Claude as a coding assistant. I set the direction and made the decisions, and I review what goes into the repository.
