import sys
r=sys.argv[1]
def sub(p,a,b):
    s=open(r+p).read(); assert a in s,(p,a); open(r+p,'w').write(s.replace(a,b,1))
sub('/hw/display/cirrus_vga.c','static int cirrus_do_copy(CirrusVGAState *s, int dst, int src, int w, int h)\n{\n','unsigned vga_copies;\nuint64_t vga_copied;\n\nstatic int cirrus_do_copy(CirrusVGAState *s, int dst, int src, int w, int h)\n{\n    vga_copies++;\n    vga_copied += w * h;\n')
sub('/ui/riscos.c','            if (n) {\n                ro_log(','            {\n                extern unsigned vga_copies;\n                extern uint64_t vga_copied;\n                static unsigned c0;\n                static uint64_t b0;\n                ro_log("%u copies, %u KB\\n", vga_copies - c0, (unsigned)((vga_copied - b0) >> 10));\n                c0 = vga_copies; b0 = vga_copied;\n            }\n            if (n) {\n                ro_log(')
