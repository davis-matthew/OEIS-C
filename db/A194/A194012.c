/*
 * A194012  Inverse permutation of A194011; every positive integer occurs
 *          exactly once.
 * https://oeis.org/A194012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k where A194011(k) = n, i.e. the inverse permutation of
 *            A194011. Method: A194011 is the array T(r,c) read by
 *            antidiagonals. T increases in r and in c, so a staircase walk
 *            finds the (r,c) with T(r,c) = n, and then the index is
 *            (r+c-1)*(r+c-2)/2 + r
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194012_rc(idx_t r, idx_t c)
{
    seq_t base = (seq_t)c * c - (seq_t)c + 1;
    if (r == 1) return base;
    idx_t even_cnt = r / 2;
    idx_t odd_cnt = 0;
    seq_t sum_odds = 0;
    if (r >= 3) {
        idx_t last_odd = (r & 1) ? r : r - 1;
        odd_cnt = ((last_odd - 3) >> 1) + 1;
        sum_odds = (seq_t)odd_cnt * ((seq_t)3 + (seq_t)last_odd) / 2;
    }
    seq_t inc_shift = (seq_t)2 * (seq_t)(c - 1) * (seq_t)odd_cnt;
    return base + (seq_t)even_cnt + sum_odds + inc_shift;
}

seq_t a(idx_t n)
{
    seq_t v = (seq_t)n;
    idx_t c = 1;
    while ((seq_t)(c + 1) * (seq_t)(c + 1) - (seq_t)(c + 1) + 1 <= v) c++;
    idx_t r = 1;
    while (c >= 1) {
        seq_t t = A194012_rc(r, c);
        if (t == v) break;
        if (t > v) c--;
        else r++;
    }
    seq_t d = (seq_t)r + (seq_t)c - 1;
    return d * (d - 1) / 2 + (seq_t)r;
}
