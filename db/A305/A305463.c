/*
 * A305463  Inverse permutation to A305458.
 * https://oeis.org/A305463
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = inverse permutation of A305458: with primorial-base
 *            digits e_i of n, recover digits d_i (low to high) with d_i = 0
 *            if e_i = 0, else d_i in [1, prime(i+1)-1] such that (product of
 *            nonzero d_j, j<=i) == e_i (mod prime(i+1)); a(n) = Sum_i d_i*P_i
 * Range:     u8 n <= 213, u16 n <= 2310, u32 n <= 2310, u64 n <= 2310,
 *            u128 n <= 2310, big any n
 * Validated: full, pass, 2311 terms through n = 2310 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A305463_prime(unsigned k)
{
    /* k-th prime, k >= 1, by trial division */
    unsigned cnt = 0;
    uint64_t c = 1;
    while (cnt < k) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

seq_t a(idx_t n)
{
    seq_t rest = (seq_t)n;
    seq_t result = 0;
    seq_t weight = 1;
    seq_t product = 1;
    unsigned i = 0;

    while (rest != 0) {
        uint64_t p = A305463_prime(i + 1);
        uint64_t e = (uint64_t)(rest % (seq_t)p);
        rest /= (seq_t)p;
        if (e != 0) {
            uint64_t qm = (uint64_t)(product % (seq_t)p);
            uint64_t d = 1;
            for (; d < p; ++d) {
                if ((qm * d) % p == e) break;
            }
            product = product * (seq_t)d;
            result += (seq_t)d * weight;
        }
        weight *= (seq_t)p;
        ++i;
    }
    return result;
}
