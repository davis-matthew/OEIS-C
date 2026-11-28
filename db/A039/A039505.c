/*
 * A039505  Odd numbers from A039502.
 * https://oeis.org/A039505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th odd number k whose "n->n/2 if even, n->3n-1 if odd"
 *            trajectory reaches 17 (search; 17 counts as first term)
 * Range:     u8 n <= 3, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A039505_reaches17(seq_t start)
{
    seq_t slow = start, fast = start;
    for (;;)
    {
        if ((slow & 1) == 0) slow = slow / 2; else slow = 3 * slow - 1;
        if (slow == 17) return true;
        for (int i = 0; i < 2; ++i)
        {
            if ((fast & 1) == 0) fast = fast / 2; else fast = 3 * fast - 1;
            if (fast == 17) return true;
        }
        if (slow == fast) return false;
    }
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 15;
    while (count < n)
    {
        k += 2;
        if (k == 17 || A039505_reaches17(k))
            ++count;
    }
    return k;
}
