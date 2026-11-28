/*
 * A076226  Numbers m such that the largest of the most frequent values in
 *          m-th row of A076221 is different from m-1.
 * https://oeis.org/A076226
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th m with largest mode of row m of A076221 != m-1;
 *            found by incremental search over rows m=1,2,..., keeping
 *            per-column coprime counts
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t A076226_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static unsigned *A076226_c = 0;      /* c[k] = #{x<=m : gcd(x,k)=1}, 1-based */
static size_t A076226_cap = 0;
static uint64_t A076226_m = 0;       /* rows processed so far */
static uint64_t *A076226_terms = 0;
static size_t A076226_nt = 0, A076226_tcap = 0;

static void A076226_step(void)
{
    uint64_t m = ++A076226_m;
    if (m + 2 > A076226_cap) {
        size_t nc = A076226_cap ? A076226_cap * 2 : 1024;
        while (nc < m + 2) nc *= 2;
        A076226_c = (unsigned *)realloc(A076226_c, nc * sizeof(unsigned));
        A076226_cap = nc;
    }
    for (uint64_t k = 1; k < m; k++)
        if (A076226_gcd(m, k) == 1) A076226_c[k]++;
    {
        unsigned cnt = 0;
        for (uint64_t x = 1; x <= m; x++)
            if (A076226_gcd(m, x) == 1) cnt++;
        A076226_c[m] = cnt;
    }
    unsigned *freq = (unsigned *)calloc(m + 2, sizeof(unsigned));
    for (uint64_t k = 1; k <= m; k++) {
        uint64_t v = (k == 1) ? A076226_c[1] - 1 : A076226_c[k];
        freq[v]++;
    }
    unsigned best = 0;
    uint64_t bestv = 0;
    for (uint64_t v = 0; v <= m; v++) {
        if (freq[v] && freq[v] >= best) { best = freq[v]; bestv = v; }
    }
    free(freq);
    if (bestv != m - 1) {
        if (A076226_nt == A076226_tcap) {
            A076226_tcap = A076226_tcap ? A076226_tcap * 2 : 64;
            A076226_terms = (uint64_t *)realloc(A076226_terms, A076226_tcap * sizeof(uint64_t));
        }
        A076226_terms[A076226_nt++] = m;
    }
}

seq_t a(idx_t n)
{
    while (A076226_nt < (size_t)n)
        A076226_step();
    return (seq_t)A076226_terms[n - 1];
}
