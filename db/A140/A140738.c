/*
 * A140738  a(n) = (A139640(n) - 7)/24.
 * https://oeis.org/A140738
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A139640(n) - 7)/24, where A139640 lists the numbers
 *            24k+7 of the form 4x^2-4xy+7y^2 but not 4x^2+4xy+7y^2 (x,y >=
 *            0). Computed by a sieve over (x,y), with the bound grown by 4x
 *            until enough terms are found
 * Range:     u8 n <= 25, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A140738_terms = NULL;
static uint64_t A140738_count = 0;

static void A140738_build(uint64_t L)
{
    size_t sz = (size_t)(L / 24 + 2);
    unsigned char *f = (unsigned char *)calloc(sz, 1);
    if (!f) return;
    long long LL = (long long)L;
    for (long long y = 0; 7 * y * y <= LL; ++y) {
        long long y2 = 7 * y * y;
        for (long long x = 0; ; ++x) {
            long long v = 4 * x * x - 4 * x * y + y2;
            if (v > LL) break;
            if (v % 24 == 7) f[v / 24] |= 1;
        }
        for (long long x = 0; ; ++x) {
            long long v = 4 * x * x + 4 * x * y + y2;
            if (v > LL) break;
            if (v % 24 == 7) f[v / 24] |= 2;
        }
    }
    uint64_t cnt = 0;
    size_t maxk = (size_t)((L >= 7) ? (L - 7) / 24 : 0);
    for (size_t k = 0; k <= maxk; ++k)
        if (f[k] == 1) cnt++;
    uint64_t *t = (uint64_t *)malloc((size_t)(cnt + 1) * sizeof(uint64_t));
    if (!t) { free(f); return; }
    uint64_t i = 0;
    for (size_t k = 0; k <= maxk; ++k)
        if (f[k] == 1) t[i++] = k;
    free(f);
    free(A140738_terms);
    A140738_terms = t;
    A140738_count = cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    static uint64_t L = 0;
    while (A140738_count < n) {
        L = (L == 0) ? 65536ULL : L * 4;
        if (L > (1ULL << 36)) return 0;
        A140738_build(L);
    }
    return (seq_t)A140738_terms[n - 1];
}
