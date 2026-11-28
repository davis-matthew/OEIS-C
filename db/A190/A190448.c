/*
 * A190448  Positions of 2 in A190445.
 * https://oeis.org/A190448
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th 2 in A190445, where A190445(m) =
 *            floor((4m+1)*phi) - 4*floor(m*phi) - 1; found by linear scan
 *            with resumable static state
 * Range:     u8 none, u16 n <= 6, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190448_isqrt(seq_t x)
{
    if (x == 0) return 0;
    seq_t r = x;
    seq_t y = (r + 1) / 2;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

/* floor(k*phi) = floor((k + floor(k*sqrt5)) / 2) */
static seq_t A190448_fphi(seq_t k)
{
    seq_t s = A190448_isqrt(k * k * (seq_t)5);
    return (k + s) / 2;
}

static seq_t A190448_A190445(seq_t m)
{
    seq_t fk = A190448_fphi((seq_t)4 * m + (seq_t)1);
    seq_t fn = A190448_fphi(m);
    return fk - (seq_t)4 * fn - (seq_t)1;
}

seq_t a(idx_t n)
{
    static idx_t have_cnt = 0;   /* number of 2s found so far */
    static seq_t have_pos = 0;   /* position of the have_cnt-th 2 */
    if (n < have_cnt || have_cnt == 0) {
        if (n < have_cnt) {
            have_cnt = 0;
            have_pos = 0;
        }
    }
    seq_t m = have_pos;
    idx_t c = have_cnt;
    while (c < n) {
        m++;
        if (A190448_A190445(m) == (seq_t)2) c++;
    }
    have_cnt = c;
    have_pos = m;
    return m;
}
