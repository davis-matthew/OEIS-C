/*
 * A031009  Position of n-th 1 in A031007.
 * https://oeis.org/A031009
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based, in A031007) of the n-th 1, where
 *            A031007 concatenates base-7 digits of 0,1,2,... each row
 *            reversed; computed by binary search on the row using digit
 *            counting
 * Range:     u8 n <= 51, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of digit 1s in base-7 representations of all integers in [0,x) */
static seq_t A031009_ones_below(seq_t x) {
    seq_t cnt = 0;
    seq_t pw = 1;
    while (pw <= x) {
        seq_t high = x / (pw * 7);
        seq_t cur = (x / pw) % 7;
        seq_t low = x % pw;
        cnt += high * pw;
        if (cur > 1) cnt += pw;
        else if (cur == 1) cnt += low;
        pw *= 7;
    }
    return cnt;
}

/* total digits in rows 0..x-1 */
static seq_t A031009_len_below(seq_t x) {
    if (x == 0) return 0;
    seq_t len = 1; /* row 0 */
    seq_t pw = 1;
    while (x > pw) {
        len += x - pw;
        pw *= 7;
    }
    return len;
}

seq_t a(idx_t n) {
    seq_t k = (seq_t)n;
    seq_t hi = 1;
    while (A031009_ones_below(hi + 1) < k) hi *= 2;
    seq_t lo = 0;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031009_ones_below(mid + 1) >= k) hi = mid;
        else lo = mid + 1;
    }
    seq_t x = lo;
    seq_t kk = k - A031009_ones_below(x);
    seq_t pos = A031009_len_below(x);
    seq_t t = x;
    for (;;) {
        if (t % 7 == 1) {
            kk--;
            if (kk == 0) break;
        }
        t /= 7;
        pos++;
    }
    return pos;
}
