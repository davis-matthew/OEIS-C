/*
 * A205864  s(k)-s(j), where the pairs (k,j) are given by A205862 and A205863,
 *          and s(k) denotes the (k+1)-st Fibonacci number.
 * https://oeis.org/A205864
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = F(k+1) - F(j+1), where (k,j) is the n-th pair with j<k
 *            and F(k+1) ≡ F(j+1) (mod 7), ordered by k then j (A205862,
 *            A205863); computed by direct enumeration
 * Range:     u8 n <= 6, u16 n <= 35, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned char A205864_res[16] =
    {1,2,3,5,1,6,0,6,6,5,4,2,6,1,0,1};

seq_t a(idx_t n)
{
    idx_t counts[7] = {0, 0, 0, 0, 0, 0, 0};
    idx_t cumulative = 0;
    idx_t k = 1;
    idx_t j = 0;

    for (;;)
    {
        unsigned int r = A205864_res[(k - 1) & 15];
        idx_t m = counts[r];
        if (cumulative + m >= n)
        {
            idx_t want = n - cumulative;
            idx_t seen = 0;
            for (idx_t t = 1; t < k; ++t)
            {
                if (A205864_res[(t - 1) & 15] == r)
                {
                    ++seen;
                    if (seen == want) { j = t; break; }
                }
            }
            break;
        }
        cumulative += m;
        counts[r] = m + 1;
        ++k;
    }

    /* x = F(m), y = F(m+1) */
    seq_t x = 0, y = 1;
    seq_t fj = 0;
    for (idx_t m = 0; m <= k; ++m)
    {
        if (m == j) fj = y;
        if (m == k) return y - fj;
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return 0;
}
