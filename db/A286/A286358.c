/*
 * A286358  Compound filter: a(n) = P(A286357(n), A161942(n)), where P(n,k) is
 *          sequence A000027 used as a pairing function.
 * https://oeis.org/A286358
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (s-1)*(s-2)/2 + k1, with k1 = A286357(n) =
 *            v2(sigma(n))+1, k2 = A161942(n) = odd part of sigma(n), s =
 *            k1+k2 (pairing function P(k1,k2) from A000027)
 * Range:     u8 n <= 15, u16 n <= 143, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sig = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            sig *= term;
        }
    }
    if (m > 1) sig *= ((seq_t)m + 1);

    seq_t k1 = 1;
    while ((sig & 1) == 0) {
        sig >>= 1;
        ++k1;
    }
    seq_t k2 = sig;
    seq_t s = k1 + k2;
    return (s - 1) * (s - 2) / 2 + k1;
}
