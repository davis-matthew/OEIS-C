/*
 * A196942  a(n) is the prime order of sequence A196941.
 * https://oeis.org/A196942
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = PrimePi(A196941(n)) with PrimePi(1)=0, where A196941(n) =
 *            min over a+b=n of the largest prime factor of a*b (1 counts as
 *            largest prime factor of 1); computed by sieve and search
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t N = (size_t)n;
    uint32_t *lpf = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    if (!lpf) abort();
    lpf[1] = 1;
    for (size_t i = 2; i <= N; ++i) {
        if (lpf[i] == 0) {
            for (size_t j = i; j <= N; j += i) lpf[j] = (uint32_t)i;
        }
    }
    uint32_t best = UINT32_MAX;
    for (size_t x = 1; x <= N / 2; ++x) {
        uint32_t la = lpf[x], lb = lpf[N - x];
        uint32_t c = la > lb ? la : lb;
        if (c < best) {
            best = c;
            if (best == 1) break;
        }
    }
    /* prime pi of best, using the sieve (best <= N) */
    uint32_t cnt = 0;
    for (uint32_t p = 2; p <= best; ++p) {
        if (lpf[p] == p) ++cnt;
    }
    free(lpf);
    return (seq_t)cnt;
}
