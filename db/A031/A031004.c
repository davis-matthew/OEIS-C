/*
 * A031004  Position of n-th 5 in A030998.
 * https://oeis.org/A031004
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (offset 0) of the n-th digit 5 in the base-7
 *            Champernowne digit string A030998; computed by counting 5-digits
 *            per block of d-digit base-7 numbers, then binary search
 * Range:     u8 n <= 29, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A031004_cnt5(idx_t x)
{
    /* number of digits equal to 5 in base-7 representations of 0..x */
    idx_t total = 0;
    idx_t pw = 1;
    while (pw <= x) {
        idx_t high = x / (pw * 7);
        idx_t cur = (x / pw) % 7;
        idx_t low = x % pw;
        total += high * pw;
        if (cur > 5) total += pw;
        else if (cur == 5) total += low + 1;
        pw *= 7;
    }
    return total;
}

seq_t a(idx_t n)
{
    idx_t k = n;
    idx_t d = 1;
    idx_t lo = 1;          /* 7^(d-1) */
    idx_t prev = 1;        /* digits before this block, including the leading "0" */
    for (;;) {
        idx_t hi = lo * 7 - 1;
        idx_t cnt = A031004_cnt5(hi) - A031004_cnt5(lo - 1);
        if (k <= cnt) break;
        k -= cnt;
        prev += 6 * lo * d;
        lo *= 7;
        d++;
    }
    idx_t hi = lo * 7 - 1;
    idx_t base = A031004_cnt5(lo - 1);
    idx_t l = lo, h = hi;
    while (l < h) {
        idx_t m = l + (h - l) / 2;
        if (A031004_cnt5(m) - base >= k) h = m;
        else l = m + 1;
    }
    idx_t x = l;
    idx_t j = k - (A031004_cnt5(x - 1) - base);
    int digs[70];
    idx_t t = x;
    for (idx_t i = d; i > 0; ) {
        i--;
        digs[i] = (int)(t % 7);
        t /= 7;
    }
    idx_t idx = 0;
    for (idx_t i = 0; i < d; i++) {
        if (digs[i] == 5) {
            j--;
            if (j == 0) { idx = i; break; }
        }
    }
    idx_t pos = prev + (x - lo) * d + idx;
    return (seq_t)pos;
}
