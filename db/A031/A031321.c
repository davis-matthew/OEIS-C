/*
 * A031321  Position of n-th 8 in A031312.
 * https://oeis.org/A031321
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 8 in the concatenation of the
 *            odd numbers (A031312). Computed by block (by digit count d),
 *            then a binary search on the odd number inside the block
 * Range:     u8 n <= 10, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of 8 digits in all integers 0..N-1 */
static seq_t A031321_g(seq_t N)
{
    seq_t cnt = 0;
    seq_t p = 1;
    while (p <= N)
    {
        seq_t t = N / p;
        seq_t high = t / 10;
        seq_t cur = t % 10;
        seq_t low = N % p;
        cnt += high * p;
        if (cur > 8) cnt += p;
        else if (cur == 8) cnt += low;
        if (p > N / 10) break;
        p *= 10;
    }
    return cnt;
}

/* number of 8s in the first m odd numbers of the d-digit block (L = 10^(d-2)) */
static seq_t A031321_F(seq_t m, seq_t L)
{
    seq_t Q = L + m / 5;
    seq_t r = m % 5;
    seq_t res = (seq_t)5 * (A031321_g(Q) - A031321_g(L));
    if (r)
    {
        seq_t q = Q, c = 0;
        while (q)
        {
            if (q % 10 == 8) c++;
            q /= 10;
        }
        res += r * c;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n - 1;
    seq_t base = 5;       /* digits consumed before this block */
    seq_t L = 1;          /* 10^(d-2) */
    idx_t d = 2;
    seq_t cnt_odds;
    for (;;)
    {
        cnt_odds = (seq_t)45 * L;
        seq_t eights = A031321_F(cnt_odds, L);
        if (k < eights) break;
        k -= eights;
        base += cnt_odds * (seq_t)d;
        L *= 10;
        d++;
    }
    seq_t lo = 0, hi = cnt_odds;
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031321_F(mid + 1, L) > k) hi = mid;
        else lo = mid + 1;
    }
    seq_t m = lo;
    seq_t j = k - A031321_F(m, L);
    seq_t num = (seq_t)10 * L + 1 + m * 2;
    seq_t pw = (seq_t)10 * L;  /* 10^(d-1) */
    idx_t idx = 0;
    for (idx_t i = 0; i < d; i++)
    {
        seq_t dig = (num / pw) % 10;
        if (dig == 8)
        {
            if (j == 0) { idx = i; break; }
            j--;
        }
        pw /= 10;
    }
    return base + m * (seq_t)d + (seq_t)idx + 1;
}
