# Changelog

## 10.2.0-riscos1-beta1 (25 December 2026)

The first public version: i386 PCs in a desktop window, a Choices window, sound, networking, an emulated 3dfx Voodoo card, MWC and RISC3D support, unpatched Windows 95, and a user guide.

Repacked the same day, before it was published:

- Windows could stall for up to 10 seconds at a time beside a busy desktop, such as a web browser. One of QEMU's housekeeping threads ran on the desktop's core and held up the rest.
- The window could be left one picture behind when the PC stopped drawing: half a word, or a clock without its "PM".
