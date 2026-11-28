/*
 * A341262  Numbers not in the Wythoff ceiling array (A341260).
 * https://oeis.org/A341262
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not of the form F(k+1)*ceil(r*phi)
 *            + (r-1)*F(k), r,k >= 1 (A341260); computed by sieving the array
 *            up to a limit
 * Range:     u8 n <= 40, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static unsigned long long A341262_ceil_phi(unsigned long long r)
{
    unsigned long long v = 5ULL * r * r;
    unsigned long long s = (unsigned long long)sqrtl((long double)v);
    while (s * s > v) s--;
    while ((s + 1) * (s + 1) <= v) s++;
    return (r + s) / 2 + 1;
}

seq_t a(idx_t n)
{
    unsigned long long L = 16ULL * (unsigned long long)n + 64;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
        if (!mark) return (seq_t)0;
        for (unsigned long long r = 1;; r++) {
            unsigned long long c = A341262_ceil_phi(r);
            unsigned long long x = c, y = c + r - 1;
            if (y > L) break;
            while (y <= L) {
                mark[y] = 1;
                unsigned long long t = x + y;
                x = y;
                y = t;
            }
        }
        unsigned long long cnt = 0, res = 0;
        for (unsigned long long m = 1; m <= L; m++) {
            if (!mark[m]) {
                cnt++;
                if (cnt == (unsigned long long)n) { res = m; break; }
            }
        }
        free(mark);
        if (res) return (seq_t)res;
        L *= 2;
    }
}
