/*
 * A190449  Positions of 3 in A190445.
 * https://oeis.org/A190449
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 3 in A190445, where A190445(k) =
 *            floor((4k+1)*phi) - 4*floor(k*phi) - 1; computed by a linear
 *            search over k
 * Range:     u8 n <= 1, u16 n <= 8, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190449_isqrt(seq_t x)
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

static seq_t A190449_floor_sqrt5_mul(seq_t k)
{
    seq_t prod = k * k;
    prod = prod * (seq_t)5;
    return A190449_isqrt(prod);
}

static seq_t A190449_A190445_a(seq_t N)
{
    const seq_t b = (seq_t)4;
    const seq_t c = (seq_t)1;
    seq_t K = b * N + c;
    seq_t fK = A190449_floor_sqrt5_mul(K);
    seq_t floor_K_phi = K + (fK - K) / 2;
    seq_t fN = A190449_floor_sqrt5_mul(N);
    seq_t floor_N_phi = N + (fN - N) / 2;
    return floor_K_phi - b * floor_N_phi - c;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    while (count < n) {
        k++;
        if (A190449_A190445_a(k) == (seq_t)3)
            count++;
    }
    return k;
}
