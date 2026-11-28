/*
 * A341334  Concatenation of all 01-words, in the order induced by A016777;
 *          see Comments.
 * https://oeis.org/A341334
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   w(1)=0, w(2)=1; for k>=3, w(k) = 0 w((k+1)/3) if k = 1 (mod 3),
 *            else 1 w(k-1-floor((k+1)/3)); a(n) = n-th digit of w(1)w(2)w(3)
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A341334_prev(uint64_t m)
{
    uint64_t sp = (m + 1) / 3;
    if (m % 3 == 1) return sp;
    return m - 1 - sp;
}

static uint64_t A341334_len(uint64_t m)
{
    uint64_t L = 1;
    while (m > 2) {
        m = A341334_prev(m);
        L++;
    }
    return L;
}

static int A341334_first(uint64_t m)
{
    if (m == 1) return 0;
    if (m == 2) return 1;
    return (m % 3 == 1) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t pos = (uint64_t)n;
    uint64_t m = 1;
    for (;;) {
        uint64_t L = A341334_len(m);
        if (pos <= L) break;
        pos -= L;
        m++;
    }
    uint64_t p = pos - 1;
    while (p > 0) {
        m = A341334_prev(m);
        p--;
    }
    return (seq_t)A341334_first(m);
}
