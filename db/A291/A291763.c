/*
 * A291763  Binary encoding of 2-digits in ternary representation of
 *          A245612(n).
 * https://oeis.org/A291763
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A289814(A245612(n)); A289814(m) = binary number whose
 *            i-th bit is 1 iff the i-th ternary digit of m is 2
 * Range:     u8 n <= 16, u16 n <= 128, u32 n <= 4102, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint32_t A245612_prime(int k)
{
    uint32_t cnt = 0, c = 1;
    while (cnt < (uint32_t)k) {
        ++c;
        bool ok = true;
        for (uint32_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

static seq_t A245612_a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    static uint32_t pr[70];
    static bool init = false;
    if (!init) {
        for (int i = 1; i <= 66; ++i) pr[i] = A245612_prime(i);
        init = true;
    }

    int r = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    seq_t prod = (seq_t)1;
    while (tmp) {
        if (tmp & 1) {
            ++r;
            idx_t e = bitpos - prev - 1;
            seq_t base = (seq_t)pr[r + 1];
            for (idx_t k = 0; k < e; ++k) prod = prod * base;
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    prod = prod * (seq_t)pr[r + 1];
    return (prod + (seq_t)1) / (seq_t)2;
}

static seq_t A289814_a(seq_t m)
{
    seq_t res = 0;
    int pos = 0;
    while (m > 0) {
        if (m % 3 == 2)
            res |= ((seq_t)1 << pos);
        m /= 3;
        pos++;
    }
    return res;
}

seq_t a(idx_t n)
{
    return A289814_a(A245612_a(n));
}
