/*
 * A190773  Positions of 2 in A190770.
 * https://oeis.org/A190773
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190770(k) = 2, where A190770(k) =
 *            floor((3k+1)/sqrt(2)) - 3*floor(k/sqrt(2)); found by a linear
 *            scan
 * Range:     u8 n <= 2, u16 n <= 40, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(sqrt(x)) by Newton iteration */
static seq_t A190773_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t g = x;
    seq_t y = (g + 1) / 2;
    while (y < g)
    {
        g = y;
        y = (g + x / g) / 2;
    }
    return g;
}

/* floor(x/sqrt(2)) = isqrt(floor(x^2/2)) */
static seq_t A190773_fd(seq_t x)
{
    return A190773_isqrt(x * x / 2);
}

static seq_t A190773_A190770(idx_t k)
{
    seq_t kk = (seq_t)k;
    return A190773_fd((seq_t)3 * kk + 1) - (seq_t)3 * A190773_fd(kk);
}

seq_t a(idx_t n)
{
    static idx_t last_n = 0;
    static idx_t last_k = 0;
    idx_t cnt, k;
    if (last_n != 0 && last_n <= n)
    {
        cnt = last_n;
        k = last_k;
    }
    else
    {
        cnt = 0;
        k = 0;
    }
    while (cnt < n)
    {
        k++;
        if (A190773_A190770(k) == (seq_t)2)
            cnt++;
    }
    last_n = n;
    last_k = k;
    return (seq_t)k;
}
