/*
 * A292260  Binary encoding of 0-digits in ternary representation of
 *          A245612(n).
 * https://oeis.org/A292260
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A291770(A245612(n)); A245612(0)=1, A245612(1)=2,
 *            A245612(2n)=3*A245612(n)-1; A291770(m) = binary mask of
 *            non-leading 0-digits of m in base 3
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

seq_t a(idx_t n)
{
    seq_t v = A245612_a(n);
    seq_t result = 0;
    seq_t mult = 1;
    while (v > 0) {
        seq_t d = v % 3;
        v /= 3;
        if (d == 0 && v > 0) result += mult;
        mult = mult * 2;
    }
    return result;
}
