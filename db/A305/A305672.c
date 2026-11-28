/*
 * A305672  Indices i where a run of nonzero values starts in A305671.
 * https://oeis.org/A305672
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th index i with A305671(i) != 0 and A305671(i-1) = 0
 *            (A305671(0) taken as 0, so a(1)=1); computed by a sigma sieve
 *            and a running frequency table, scanning composites in order
 * Range:     u8 n <= 6, u16 n <= 31, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

seq_t a(idx_t n)
{
    static uint32_t *sig = NULL;
    static size_t L = 0;
    static uint32_t *freq = NULL;
    static size_t freq_cap = 0;
    static idx_t *starts = NULL;
    static size_t nstarts = 0, starts_cap = 0;
    static size_t next_m = 4;
    static idx_t comp_idx = 0;
    static uint32_t best_count = 0, best_ties = 0;
    static bool prev_zero = true;

    while (nstarts < (size_t)n)
    {
        if (next_m > L)
        {
            size_t newL = L ? L * 2 : ((size_t)1 << 16);
            uint32_t *ns = (uint32_t *)calloc(newL + 1, sizeof(uint32_t));
            if (!ns) exit(1);
            for (size_t d = 1; d <= newL; d++)
                for (size_t k = d; k <= newL; k += d)
                    ns[k] += (uint32_t)d;
            free(sig);
            sig = ns;
            L = newL;
            uint32_t mx = 0;
            for (size_t k = 1; k <= L; k++)
                if (sig[k] > mx) mx = sig[k];
            if ((size_t)mx >= freq_cap)
            {
                size_t nc = (size_t)mx + 1;
                uint32_t *nf = (uint32_t *)realloc(freq, nc * sizeof(uint32_t));
                if (!nf) exit(1);
                memset(nf + freq_cap, 0, (nc - freq_cap) * sizeof(uint32_t));
                freq = nf;
                freq_cap = nc;
            }
        }
        size_t m = next_m++;
        uint32_t s = sig[m];
        if ((size_t)s == m + 1) continue; /* prime */
        uint32_t c = ++freq[s];
        if (c > best_count) { best_count = c; best_ties = 1; }
        else if (c == best_count) best_ties++;
        comp_idx++;
        bool nonzero = (best_ties == 1);
        if (nonzero && prev_zero)
        {
            if (nstarts >= starts_cap)
            {
                size_t nc = starts_cap ? starts_cap * 2 : 64;
                idx_t *nsr = (idx_t *)realloc(starts, nc * sizeof(idx_t));
                if (!nsr) exit(1);
                starts = nsr;
                starts_cap = nc;
            }
            starts[nstarts++] = comp_idx;
        }
        prev_zero = !nonzero;
    }
    return (seq_t)starts[n - 1];
}
