typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8;
asm(".section .start,\"ax\"\n .globl _start\n_start: .space 0x100\n lis 1,8\n bl cmain\n1: b 1b\n .text\n .balign 4\n .globl blob\nblob: .incbin \"loop364.bin\"\n");
extern const u32 blob[91];
#define OUT ((volatile u32 *)0x100000)
#define seed (*(u64 *)0x92000)
#define REG ((u32 *)0x93000)      /* 0..31, cr, ctr, xer */
#define LOOP ((u32 *)0x9456c)
static u32 rnd(void){ seed = seed*6364136223846793005ull+1442695040888963407ull; return (u32)(seed>>33)^(u32)(seed>>17); }
/* runs the loop with REG, puts them back */
extern void go(void);
asm(" .text\n .globl go\ngo: stwu 1,-256(1)\n mflr 0\n stw 0,260(1)\n stmw 2,16(1)\n lis 2,9\n ori 2,2,0x3000\n stw 1,0x100(2)\n"
 " lwz 0,128(2)\n mtcr 0\n lwz 0,132(2)\n mtctr 0\n lwz 0,136(2)\n mtxer 0\n lwz 0,0(2)\n lmw 3,12(2)\n"
 " lis 1,9\n ori 1,1,0x456c\n mtlr 1\n lis 1,9\n ori 1,1,0x3000\n blr\n .globl back\nback: stmw 3,12(1)\n stw 0,0(1)\n mfcr 0\n stw 0,128(1)\n mfctr 0\n stw 0,132(1)\n mfxer 0\n stw 0,136(1)\n"
 " lwz 1,0x100(1)\n lmw 2,16(1)\n lwz 0,260(1)\n mtlr 0\n addi 1,1,256\n blr\n");
extern void back(void);
void cmain(void)
{
    u32 h = 5381, i, k, n;
    seed = SEED;
    for (i = 0; i < 91; i++) LOOP[i] = blob[i];
    LOOP[91] = 0x48000000 | (((u32)back - (u32)&LOOP[91]) & 0x3fffffc);
    for (i = 0; i < 92; i += 4) asm volatile("dcbst 0,%0\n sync\n icbi 0,%0\n sync\n isync" :: "r"(&LOOP[i]));
    u8 *m = (u8 *)0x200000;                         /* 64K to play in */
    for (k = 0; k < ROUNDS; k++) {
        u32 c = rnd() % 16, *r = REG, span = 0x10000;
        for (i = 0; i < span; i += 4) *(u32 *)(m + i) = (k & 3) ? rnd() : (rnd() & 1 ? 0x01020304 : 0);
        if (k % 5 == 0) for (i = 0; i < span; i += 4) if (rnd() & 3) *(u32 *)(m + i) = 0xaaaaaaaa;
        for (i = 0; i < 32; i++) r[i] = rnd();
        u32 tab = 0x210000 + (rnd() % 0xc00 & ~3u); if (c == 1 || c == 11) tab = 0x210c04 + (rnd() % 0x3f0 & ~3u);
        for (i = 0; i < 256; i++) *(u32 *)(tab + 4 * i) = c > 10 ? (c > 12 && rnd() % 100 < c - 12 ? rnd() & 255 : i) : (rnd() & 7) ? rnd() & 255 : c == 2 ? rnd() : i;
        n = c < 3 ? rnd() % 4 : rnd() % 700; if (c == 12) n = rnd() % 40;
        r[3] = 0x200000 + rnd() % 0x6000; r[6] = 0x208000 + rnd() % 0x6000; if (rnd() & 7) { r[3] &= ~3u; r[6] &= ~3u; }
        if (c == 3) r[6] = r[3] + (rnd() % 64) - 32;  /* on top of each other */
        if (c == 4) r[3] = 0x201000 - 4 * (rnd() % 5);
        if (c == 5) r[6] = 0x209000 - 4 * (rnd() % 5);
        r[4] = 3; r[12] = 8; r[10] = 24;
        if (c == 6) { r[12] = 4; r[10] = 28; r[4] = 7; }
        if (c == 7) { r[12] = 2; r[10] = 30; r[4] = 15; }
        if (c == 8) { r[12] = 1; r[10] = 31; r[4] = 31; }
        if (c == 9) r[4] = rnd() % 4;
        r[11] = tab; r[31] = n; r[9] = *(u32 *)(m + rnd() % 0xfff0); r[30] = c == 10 ? r[9] : ~r[9];
        if (rnd() & 1) r[5] = 0xffffffffu; else r[5] >>= rnd() & 31;
        if (rnd() & 1) r[29] = 0xffffffffu; else r[29] <<= rnd() & 31;
        r[32] = rnd(); r[33] = rnd(); r[34] = rnd() & 0xe000007f;
        go();
        for (i = 0; i < 35; i++) if (i != 1 && i != 2) h = h * 33 + r[i];
        for (i = 0; i < 0x12000; i += 4) h = h * 33 + *(u32 *)(m + i);
        OUT[1 + k % 64] = h;
        if (!(k % 200)) OUT[70 + k / 200] = h;
        OUT[66] = k;
    }
    OUT[0] = h; OUT[67] = 0x600df00d; for (;;) ;
}
