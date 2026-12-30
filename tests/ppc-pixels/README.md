Checks patch 0088: runs Mac OS 9.2.1's own picture loop on random rows in a bare Power Mac, once as translated code and once by the short way, and compares every register and all the memory.

The loop is Apple's, so it isn't here. It's 364 bytes, `loop364.bin`, taken from the memory of your own running Mac.

`run.sh QEMU ROUNDS SEED` ends with SAME, or the first differences.
