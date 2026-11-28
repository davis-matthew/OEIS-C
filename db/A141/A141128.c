/*
 * A141128  Sum over unitary prime power divisors p^k of n of A025528(p^k).
 * https://oeis.org/A141128
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{p^k || n, k>0} A025528(p^k), where A025528(m) =
 *            number of prime powers p^j <= m, j>0 (computed by sieve)
 * Range:     u8 n <= 1438, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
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

    idx_t qs[64];
    int nq = 0;
    idx_t m = n;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            idx_t q = 1;
            while (m % p == 0) { m /= p; q *= p; }
            qs[nq++] = q;
        }
    }
    if (m > 1) qs[nq++] = m;

    idx_t mx = 0;
    for (int i = 0; i < nq; ++i) if (qs[i] > mx) mx = qs[i];

    size_t sz = (size_t)mx + 1;
    uint8_t *comp = (uint8_t *)malloc(sz);
    uint8_t *pp = (uint8_t *)malloc(sz);
    if (!comp || !pp) { free(comp); free(pp); return 0; }
    memset(comp, 0, sz);
    memset(pp, 0, sz);

    for (idx_t p = 2; p <= mx; ++p) {
        if (comp[p]) continue;
        for (idx_t j = p * p; j <= mx && j >= p; j += p) comp[j] = 1;
        idx_t c = p;
        for (;;) {
            pp[c] = 1;
            if (c > mx / p) break;
            c *= p;
        }
    }

    seq_t total = 0;
    for (int i = 0; i < nq; ++i) {
        uint64_t cnt = 0;
        for (idx_t j = 2; j <= qs[i]; ++j) cnt += pp[j];
        total += (seq_t)cnt;
    }

    free(comp);
    free(pp);
    return total;
}
