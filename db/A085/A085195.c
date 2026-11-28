/*
 * A085195  Partial sums of A085194.
 * https://oeis.org/A085195
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0, a(n) = a(n-1) + A085194(n-1)
 * Range:     u8 n <= 13, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A085194_binom(idx_t N, idx_t K)
{
    if (K > N) return 0;
    if (K > N - K) K = N - K;
    unsigned __int128 r = 1;
    for (idx_t i = 1; i <= K; ++i)
        r = r * (unsigned __int128)(N - K + i) / i;
    return r;
}

static unsigned __int128 A085194_count(idx_t rem, idx_t bal)
{
    if (bal > rem) return 0;
    if ((rem - bal) & 1) return 0;
    idx_t t = (rem + bal) / 2;
    return A085194_binom(rem, t) - A085194_binom(rem, t + 1);
}

static seq_t A085194_unrank(idx_t m, unsigned __int128 k)
{
    idx_t rem = 2 * m - 1;
    idx_t bal = 1;
    seq_t val = (seq_t)1;
    while (rem > 0)
    {
        if (bal == 0)
        {
            val = (val << 1) | 1;
            ++bal;
        }
        else
        {
            unsigned __int128 c0 = A085194_count(rem - 1, bal - 1);
            if (k < c0)
            {
                val = val << 1;
                --bal;
            }
            else
            {
                val = (val << 1) | 1;
                k -= c0;
                ++bal;
            }
        }
        --rem;
    }
    return val;
}

static seq_t A085194_a(idx_t n)
{
    unsigned __int128 target = (unsigned __int128)n + 1;
    idx_t m = 1;
    unsigned __int128 C = 1;
    while (C <= target)
    {
        C = C * (unsigned __int128)(2 * (2 * m + 1)) / (unsigned __int128)(m + 2);
        ++m;
    }
    seq_t w0 = A085194_unrank(m, (unsigned __int128)n);
    seq_t w1 = A085194_unrank(m, (unsigned __int128)n + 1);
    return (w1 - w0) >> 1;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t k = 0; k < n; ++k)
        s += A085194_a(k);
    return s;
}
