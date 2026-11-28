/*
 * A031083  Position of n-th 6 in A031076.
 * https://oeis.org/A031083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position in A031076 (base-9 Champernowne digits) of the
 *            n-th digit 6; found by counting 6s per digit-length block, then
 *            binary search on the number containing it, then a scan of that
 *            number's digits
 * Range:     u8 n <= 22, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of digit 6s in base-9 representations of 0..y (inclusive) */
static seq_t A031083_incl6(seq_t y)
{
    seq_t total = 0;
    seq_t w = 1;
    for (;;) {
        seq_t q = y / w;
        if (q == 0) break;
        seq_t high = q / 9;
        seq_t cur = q % 9;
        seq_t low = y % w;
        total += high * w;
        if (cur > 6) total += w;
        else if (cur == 6) total += low + 1;
        if (w > y / 9) break;
        w *= 9;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n;
    seq_t pow9 = 1;       /* 9^(L-1) */
    seq_t D = 0;          /* digits before current block */
    idx_t L = 1;
    for (;; ++L) {
        seq_t cnt;
        if (L == 1) cnt = 1;
        else cnt = pow9 + (seq_t)(L - 1) * 8 * (pow9 / 9);
        if (k > cnt) {
            k -= cnt;
            D += (seq_t)8 * pow9 * (seq_t)L;
            pow9 *= 9;
        } else break;
    }
    seq_t base = A031083_incl6(pow9 - 1);
    /* smallest x in [pow9, 9*pow9) with incl6(x) - base >= k */
    seq_t lo = pow9, hi = pow9 * 9 - 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031083_incl6(mid) - base >= k) hi = mid;
        else lo = mid + 1;
    }
    seq_t x = lo;
    seq_t r = k - (A031083_incl6(x - 1) - base);   /* r-th 6 within x */
    int digs[300];
    int len = 0;
    seq_t t = x;
    while (t > 0) {
        digs[len++] = (int)(t % 9);
        t /= 9;
    }
    seq_t j = 0;
    seq_t seen = 0;
    for (int i = len - 1; i >= 0; --i) {
        ++j;
        if (digs[i] == 6) {
            ++seen;
            if (seen == r) break;
        }
    }
    return D + (x - pow9) * (seq_t)L + j;
}
