/*
 * A341488  a(0) = 1, and for any n > 0, a(n) = A341458(a(n-1), n).
 * https://oeis.org/A341488
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(0) = 1, a(n) = A341458(a(n-1), n), where A341458(r,c) =
 *            A000069^{-1}(A341288(A000069(r), A000069(c))) with
 *            A000069^{-1}(m) = floor(m/2)+1; computed by iterating from a(0)
 * Range:     u8 n <= 128, u16 n <= 32768, u32 n <= 32769, u64 n <= 32769,
 *            u128 n <= 32769, big n <= 13717
 * Validated: full, timeout, 13718 terms through n = 13717 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A341488_odious(uint64_t n)
{
    uint64_t m = n - 1;
    uint64_t x = m;
    int parity = 0;
    while (x) {
        parity ^= (int)(x & 1);
        x >>= 1;
    }
    return m * 2 + (parity ? 0 : 1);
}

static seq_t A341488_prod(uint64_t a, uint64_t b)
{
    seq_t res = 0;
    for (uint64_t ub = a; ub; ub &= ub - 1) {
        uint64_t u = (uint64_t)__builtin_ctzll((unsigned long long)ub);
        for (uint64_t vb = b; vb; vb &= vb - 1) {
            uint64_t v = (uint64_t)__builtin_ctzll((unsigned long long)vb);
            seq_t bit = (seq_t)1 << (int)(u ^ v);
            res ^= bit;
        }
    }
    return res;
}

static seq_t A341488_T(seq_t r, idx_t c)
{
    uint64_t ro = A341488_odious((uint64_t)(long long)r);
    uint64_t co = A341488_odious((uint64_t)c);
    seq_t m = A341488_prod(ro, co);
    return (m >> 1) + 1;
}

seq_t a(idx_t n)
{
    seq_t v = 1;
    for (idx_t k = 1; k <= n; k++)
        v = A341488_T(v, k);
    return v;
}
