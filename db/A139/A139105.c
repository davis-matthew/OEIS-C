/*
 * A139105  Bisection of A139101.
 * https://oeis.org/A139105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = A139101(2n-1); A139101(m) = digits d_i for i=1..p_m-1,
 *            d_i=0 if i prime else 1 (sieve)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t m = 2 * n - 1;
    size_t limit = 20;
    if (m >= 6) {
        double nn = (double)m;
        limit = (size_t)(nn * (log(nn) + log(log(nn))) + 10.0);
    }
    for (;;) {
        char *sv = (char*)malloc(limit + 1);
        if (!sv) exit(EXIT_FAILURE);
        for (size_t i = 0; i <= limit; ++i) sv[i] = 1;
        sv[0] = 0; sv[1] = 0;
        for (size_t p = 2; p * p <= limit; ++p)
            if (sv[p])
                for (size_t j = p * p; j <= limit; j += p) sv[j] = 0;
        idx_t cnt = 0;
        size_t pn = 0;
        for (size_t i = 2; i <= limit; ++i) {
            if (sv[i]) {
                ++cnt;
                if (cnt == m) { pn = i; break; }
            }
        }
        if (pn == 0) {
            free(sv);
            limit *= 2;
            continue;
        }
        seq_t result = 0;
        for (size_t i = 1; i < pn; ++i) {
            result = result * 10 + (sv[i] ? 0 : 1);
        }
        free(sv);
        return result;
    }
}
