/*
 * A031041  Position of n-th 5 in A031035.
 * https://oeis.org/A031041
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 5 in A031035 (base-8 Champernowne
 *            string). Computed by binary search on the integer k holding the
 *            n-th 5, using a digit count of 5s in 1..k
 * Range:     u8 n <= 10, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

/* number of base-8 digits equal to 5 in all integers 1..k */
static seq_t A031041_count5(seq_t k)
{
    seq_t total = 0;
    seq_t pw = 1;
    while (pw <= k)
    {
        seq_t high = k / (pw * 8);
        seq_t cur = (k / pw) % 8;
        seq_t low = k % pw;
        total += high * pw;
        if (cur > 5)
            total += pw;
        else if (cur == 5)
            total += low + 1;
        pw *= 8;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t lo = 1, hi = N * 8;
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031041_count5(mid) >= N)
            hi = mid;
        else
            lo = mid + 1;
    }
    seq_t k = lo;
    seq_t r = N - A031041_count5(k - 1); /* r-th 5 within k, from the left */

    /* digits in 1..k-1 */
    seq_t D = 0;
    seq_t start = 1;
    seq_t len = 1;
    seq_t km1 = k - 1;
    while (start <= km1)
    {
        seq_t end = start * 8 - 1;
        if (end > km1)
            end = km1;
        D += (end - start + 1) * len;
        start *= 8;
        len++;
    }

    int digs[64];
    int cnt = 0;
    seq_t t = k;
    while (t > 0)
    {
        digs[cnt++] = (int)(long long)(t % 8);
        t /= 8;
    }
    long long need = (long long)r;
    for (int i = cnt - 1; i >= 0; --i)
    {
        if (digs[i] == 5)
        {
            need--;
            if (need == 0)
                return D + (seq_t)(cnt - i);
        }
    }
    return D;
}
