/*
 * A190450  Positions of 4 in A190445.
 * https://oeis.org/A190450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190445(m) = 4, where A190445(m) =
 *            floor((4m+1)*phi) - 4*floor(m*phi) - 1; found by a linear search
 *            over m
 * Range:     u8 none, u16 n <= 4, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A190450_isqrt(seq_t x)
{
    if (x == 0)
        return 0;
    seq_t lo = 0;
    seq_t hi = x;
    while (lo <= hi) {
        seq_t mid = lo + ((hi - lo) >> 1);
        if (mid != 0 && mid > x / mid)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return hi;
}

static seq_t A190450_floor_phi_mul(seq_t k)
{
    seq_t s = A190450_isqrt(k * k * (seq_t)5);
    return k + (s - k) / 2;
}

static seq_t A190445_a(seq_t m)
{
    seq_t K = (seq_t)4 * m + (seq_t)1;
    return A190450_floor_phi_mul(K) - (seq_t)4 * A190450_floor_phi_mul(m) - (seq_t)1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        if (A190445_a((seq_t)m) == (seq_t)4)
            count++;
    }
    return (seq_t)m;
}
