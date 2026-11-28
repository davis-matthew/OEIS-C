/*
 * A187945  Positions of 1 in A187944; complement of A101864.
 * https://oeis.org/A187945
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer that is not a Wythoff BB number
 *            (A101864); found by binary search on m - U(U(m)) = n, where U(m)
 *            = m - floor((m+1)/phi) counts upper Wythoff numbers <= m
 * Range:     u8 n <= 3, u16 n <= 75, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A187945_isqrt(seq_t x)
{
    if (x == 0) return 0;
    seq_t hi = 1;
    while (hi <= x / hi) hi <<= 1;
    seq_t lo = 0;               /* lo*lo <= x < hi*hi */
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) lo = mid; else hi = mid;
    }
    return lo;
}

/* number of lower Wythoff numbers <= m: floor((m+1)/phi) */
static seq_t A187945_L(seq_t m)
{
    seq_t x = m + 1;
    seq_t s = A187945_isqrt((seq_t)5 * x * x);
    return (s - x) / 2;
}

static seq_t A187945_U(seq_t m)
{
    return m - A187945_L(m);
}

static seq_t A187945_f(seq_t m)
{
    return m - A187945_U(A187945_U(m));
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    seq_t lo = target;
    seq_t hi = target * 2 + 4;
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (A187945_f(mid) >= target) hi = mid; else lo = mid + 1;
    }
    return lo;
}
