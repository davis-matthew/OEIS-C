/*
 * A318441  a(n) = Sum_{d|n} [moebius(n/d) > 0]*A033879(d).
 * https://oeis.org/A318441
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} [mu(n/d) > 0]*(2*d - sigma(d)); sums over
 *            squarefree k=n/d with an even number of prime factors
 * Range:     i8 n <= 130, i16 n <= 15119, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    idx_t pr[24];
    int ex[24];
    int cnt = 0;
    idx_t t = n;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; ++e; }
            pr[cnt] = p; ex[cnt] = e; ++cnt;
        }
    }
    if (t > 1) { pr[cnt] = t; ex[cnt] = 1; ++cnt; }

    seq_t total = 0;
    uint32_t masks = (uint32_t)1 << cnt;
    for (uint32_t mask = 0; mask < masks; ++mask) {
        if (__builtin_popcount(mask) & 1) continue;
        seq_t d = 1, sig = 1;
        for (int i = 0; i < cnt; ++i) {
            int e = ex[i] - (int)((mask >> i) & 1U);
            seq_t p = (seq_t)pr[i];
            seq_t pk = 1, s = 1;
            for (int j = 0; j < e; ++j) {
                pk *= p;
                s += pk;
            }
            d *= pk;
            sig *= s;
        }
        total += (seq_t)2 * d - sig;
    }
    return total;
}
