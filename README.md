# QEMU for RISC OS

[QEMU](https://www.qemu.org) 10.2.0, the open-source emulator, for RISC OS 5. It's a PC that runs Windows 95 and its games, or a Power Mac that runs Mac OS 9, in a window on the desktop.

![Windows 95 in a window](docs/guide/images/windows95.png)

**Status: 10.2.0-riscos1 beta 5.** Tried on a Raspberry Pi 4 and an ARMX6, mostly with Windows 95 and Mac OS 9.2.1. Windows 98 Second Edition works on the Pi 4 too.

## What it does

- **PCs from a 486 to a Pentium III,** as many as you like, set up in a Choices window.
- **Power Macs,** with a G3 or a G4, for Mac OS 9.
- **Windows 95 unchanged:** no "Windows protection error" on a fast processor, and no patch needed.
- **Uses the other cores:** with [MWC](https://github.com/adyoull/riscos-mwc) the emulated computer runs beside the desktop. It works on one core too.
- **Graphics** through [RISC3D](https://github.com/adyoull/riscos-risc3d), and a graphics card of our own for 3D games, RISC3D GFX. Its drivers are supplied: Direct3D for Windows 95, and OpenGL and QuickDraw 3D for Mac OS 9. There's an emulated 3dfx Voodoo card too.
- **Sound, networking,** and CDs and floppies dropped on the window.

No operating system is supplied: you need your own.

## Speed

Windows 95, with MWC 1.24 and RISC3D. Games are in frames a second. The figures are beta 2's, but for the 3dfx card and RISC3D GFX; later betas are the same or a little faster.

| | Raspberry Pi 4 | ARMX6 |
|---|---|---|
| Windows 95 ready to use | 26 seconds | about a minute |
| Age of Empires, battle, 800x600 | 48-65 | 5-9 |
| Age of Empires II, town, 1024x768 | 39-47 | 5 |
| Populous: The Beginning, 640x480 | 27 | 4-5 |
| Populous, Direct3D on RISC3D GFX | 27-28 | 4 |
| Populous, Direct3D on the 3dfx card | 20 | 3 |

Mac OS 9.2.1 on a G3 with 256 MB:

| | Raspberry Pi 4 | ARMX6 |
|---|---|---|
| Finished desktop | about 2 minutes | about 5 minutes |
| Quake III Arena demo, its timed demo, 640x480 | 20 | not tried |
| Age of Empires II Gold, the first town, 800x600 | 34-38 | not tried |

## Requirements

- RISC OS 5.
- `!SharedLibs` and `!MesaLibs` 20.3.5-36 or later, from PackMan.
- Recommended: RISC3D, and MWC: 1.18 or later works, and the newest is best.
- For sound: StreamManager and SharedSoundBuffer, John Duffell's freeware, in ssb.zip on the [!RDPClient page](https://orac.co.uk/software/rdpclient/rdpclient.html).

## Changes

Everything changed in QEMU and its libraries is listed in [CHANGELOG.md](CHANGELOG.md).

## Installing Windows 95

It installs from its own CD: see Chapter 5 of the user guide. Most Windows 95 CDs can't start a PC, so each release has a FreeDOS start-up floppy, `FreeDOS-floppy.zip`.

## Installing Mac OS 9

From its CD: see Chapter 12 of the user guide.

## RISC3D GFX drivers

They're in `!QEMU` already, and go in the drive by themselves when you choose the card. Each release also has them on their own, as `RISC3D-GFX-Windows9x.zip` and `RISC3D-GFX-MacOS9.zip`. They only work with this QEMU's RISC3D GFX card, not with a real graphics card or another emulator.

## User guide

[docs/guide/index.html](docs/guide/index.html). It's in the application too, on the icon bar menu.

## What's here

| | |
|---|---|
| `patches/` | the port: 100 patches on QEMU v10.2.0 |
| `app/!QEMU` | the application, without its three programs and the guide |
| `docs/guide/` | the user guide; `art/guide.py` makes it |
| `windows/risc3d-gfx/` | the RISC3D GFX card's Windows driver |
| `macos/risc3d-gfx/` | the same card's driver for Mac OS 9 |
| `openbios/` | one addition to OpenBIOS, the Power Mac's firmware: its sound chip |
| `seabios/` | one correction to SeaBIOS 1.17.0 (the clock was wrong after 21:51), and the configuration |
| `slirp/`, `glib-patches/` | changes to libslirp 4.7.0, GLib 2.80.0, pixman 0.42.2 and zlib 1.3.1 |
| `build/`, `tests/`, `art/` | build scripts, tests and profiling tools, icons |

Each release has the **complete source** as `qemu-...-source.tar.xz`, with QEMU and everything it needs.

## Building

You need [riscos-crossdev](https://github.com/adyoull/riscos-crossdev) with [UnixLib](https://github.com/adyoull/riscos-unixlib) 5.0.3.21 or later, [riscos-mesa](https://github.com/adyoull/riscos-mesa)'s devkit, and GLib, pixman, PCRE2 and libintl as [riscos-gtk](https://github.com/adyoull/riscos-gtk) builds them. The scripts expect QEMU in `/work/q-v10.2.0`; change the paths in them to yours.

```
git clone --branch v10.2.0 https://gitlab.com/qemu-project/qemu.git q-v10.2.0
cd q-v10.2.0
git am ../riscos-qemu/patches/*.patch
```

The RISC3D GFX driver's disc is already in `app/!QEMU/Drivers`; `windows/risc3d-gfx/mk.sh` makes it, and `macos/risc3d-gfx/mk.sh` the one for the Mac.

Then run `build/cfgm.sh`, `ninja qemu-system-i386`, `build/cfgppc.sh`, `ninja qemu-system-ppc`, and `build/front.sh` for the Choices window. Strip the programs and name them `qemu-i386` and `qemu-ppc`, type &E1F.

## Problems

Please open an issue, and attach `<Wimp$ScrapDir>.qemulog`.

## Licence and credits

GPL version 2, as QEMU: see `LICENSE`, and `app/!QEMU/Licences` for the rest. QEMU is by Fabrice Bellard and the QEMU team. The 3dfx card's emulation is based on Aaron Giles's, from MAME by way of DOSBox-X. The RISC3D GFX card's Windows driver has the MIT licence, with Jaroslav Hensl's VMDISP9x and Michal Necasek's BOXV9x in it; its Mac drivers have it too, and are all new. The Mac's sound chip follows Mark Cave-Ayland's.

I've used AI to help with this. The code, build scripts and documentation were written with Anthropic's Claude as a coding assistant. I set the direction and made the decisions, and I review what goes into the repository.
