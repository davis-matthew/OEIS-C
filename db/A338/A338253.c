/*
 * A338253  Inverse permutation to A338251.
 * https://oeis.org/A338253
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = A053738^{-1}(inverse Gray code of the binary expansion of
 *            the negabinary representation of n); a(0)=0. This inverts
 *            A338251
 * Range:     u8 n <= 213, u16 n <= 5461, u32 n <= 5461, u64 n <= 5461,
 *            u128 n <= 5461, big any n
 * Validated: full, pass, 5462 terms through n = 5461 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    const uint64_t M = 0xAAAAAAAAAAAAAAAAULL;
    uint64_t v = (uint64_t)n;
    uint64_t g = (v + M) ^ M;          /* negabinary digits of n, read as binary */
    uint64_t m = g;                    /* inverse Gray code */
    m ^= m >> 1;
    m ^= m >> 2;
    m ^= m >> 4;
    m ^= m >> 8;
    m ^= m >> 16;
    m ^= m >> 32;
    unsigned L = 0;
    uint64_t t = m;
    while (t) { L++; t >>= 1; }
    uint64_t off = m - ((uint64_t)1 << (L - 1));
    seq_t cum = 0;
    seq_t p = 1;
    unsigned l;
    for (l = 1; l + 2 <= L; l += 2) {
        cum += p;
        p *= 4;
    }
    return cum + (seq_t)off + 1;
}
