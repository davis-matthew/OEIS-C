/*
 * A160742  a(n) = A151566(n)*2.
 * https://oeis.org/A160742
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A151566(n); A151566(2m) = 2*Sum_{k=0..m-1}
 *            2^popcount(k), A151566(2m+1) = A151566(2m) + 2^popcount(m)
 * Range:     u8 n <= 29, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Sum_{k=0}^{m-1} 2^popcount(k), computed bitwise in O(log m) */
static seq_t A160742_g(idx_t m)
{
    seq_t total = 0;
    seq_t p3 = 1; /* 3^i */
    for (int i = 0; i < 64; ++i) {
        if ((m >> i) & 1) {
            unsigned c = (unsigned)__builtin_popcountll((unsigned long long)((m >> i) >> 1));
            seq_t t = p3;
            for (unsigned j = 0; j < c; ++j) t = t * 2;
            total += t;
        }
        p3 = p3 * 3;
    }
    return total;
}

static seq_t A151566_a(idx_t n)
{
    if (n == 0) return 0;
    idx_t half = n >> 1;
    seq_t r = (seq_t)2 * A160742_g(half);
    if (n & 1) {
        unsigned pc = (unsigned)__builtin_popcountll((unsigned long long)half);
        seq_t t = 1;
        for (unsigned j = 0; j < pc; ++j) t = t * 2;
        r += t;
    }
    return r;
}

seq_t a(idx_t n)
{
    return (seq_t)2 * A151566_a(n);
}
