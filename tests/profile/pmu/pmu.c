/* pmu set E1..E6 : count these events (hex) on core 0 from now. pmu read FILE LABEL : append the counts. pmu off */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void pmu_set(const unsigned *ev);        /* six */
extern void pmu_read(unsigned *out);            /* cycles/64, six counts, SCTLR, ACTLR, PMCR, TTBR0, TTBR1, TTBCR, PRRR, NMRR */
extern void pmu_off(void);
int main(int c, char **v)
{
    unsigned e[6] = {0}, o[16] = {0}; int i;
    if (c > 1 && !strcmp(v[1], "set")) { for (i = 0; i < 6 && i + 2 < c; i++) e[i] = strtoul(v[i + 2], 0, 16); pmu_set(e); return 0; }
    if (c > 1 && !strcmp(v[1], "off")) { pmu_off(); return 0; }
    if (c > 3 && !strcmp(v[1], "read")) {
        FILE *f; pmu_read(o); f = fopen(v[2], "a"); if (!f) return 1;
        fprintf(f, "%s cycles %llu counts", v[3], (unsigned long long)o[0] * 64);
        for (i = 1; i < 7; i++) fprintf(f, " %u", o[i]);
        fprintf(f, " | sctlr %08x actlr %08x pmcr %08x ttbr0 %08x ttbr1 %08x ttbcr %08x prrr %08x nmrr %08x ovf %08x\n", o[7], o[8], o[9], o[10], o[11], o[12], o[13], o[14], o[15]);
        fclose(f); return 0;
    }
    return 2;
}
