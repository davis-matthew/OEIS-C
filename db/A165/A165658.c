/*
 * A165658  Denominators of A002110 divided by A102647, starting from the
 *          second term of both.
 * https://oeis.org/A165658
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A102647(n+1) / gcd(A002110(n), A102647(n+1)), where
 *            A102647(n+1) = Product_{j=1..n} (prime(n+1) mod prime(j)); each
 *            prime dividing the product is cancelled once from a single
 *            remainder before multiplying, so no intermediate exceeds the
 *            final value
 * Range:     u8 n <= 8, u16 n <= 11, u32 n <= 16, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    size_t need = (size_t)n + 1;
    uint64_t *pr = (uint64_t *)malloc(need * sizeof(uint64_t));
    uint64_t *r;
    size_t cnt = 0;
    uint64_t c = 2;
    seq_t B = 1;
    size_t j, k;
    if (!pr) return 0;
    while (cnt < need) {
        int isp = 1;
        size_t i;
        for (i = 0; i < cnt; i++) {
            if (pr[i] * pr[i] > c) break;
            if (c % pr[i] == 0) { isp = 0; break; }
        }
        if (isp) pr[cnt++] = c;
        c++;
    }
    r = (uint64_t *)malloc((need) * sizeof(uint64_t));
    if (!r) { free(pr); return 0; }
    for (j = 0; j < (size_t)n; j++)
        r[j] = pr[n] % pr[j];
    /* cancel each prime of the primorial once, if it divides the product */
    for (k = 0; k < (size_t)n; k++) {
        uint64_t p = pr[k];
        for (j = 0; j < (size_t)n; j++) {
            if (r[j] % p == 0) {
                r[j] /= p;
                break;
            }
        }
    }
    for (j = 0; j < (size_t)n; j++)
        B *= (seq_t)r[j];
    free(r);
    free(pr);
    return B;
}
