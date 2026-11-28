/*
 * A031294  Position of n-th 7 in A007376.
 * https://oeis.org/A031294
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = position (offset 0) of the n-th digit 7 in the
 *            concatenation 0,1,2,3,... (A007376); computed by block counting
 *            plus binary search
 * Range:     u8 n <= 22, u16 n <= 5563, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A031294_count7(idx_t x) {
    /* number of digit 7s in all numbers 0..x */
    idx_t c = 0;
    for (idx_t p = 1; p <= x; p *= 10) {
        idx_t high = x / (p * 10);
        idx_t cur = (x / p) % 10;
        idx_t low = x % p;
        c += high * p;
        if (cur > 7) c += p;
        else if (cur == 7) c += low + 1;
        if (p > x / 10) break;
    }
    return c;
}

seq_t a(idx_t n) {
    idx_t r = n;
    if (r <= 1) return (seq_t)7;
    r -= 1;
    idx_t pos = 10;
    idx_t d = 2;
    idx_t start = 10;
    idx_t p9 = 10; /* 10^(d-1) */
    for (;;) {
        idx_t cnt = p9 + (d - 1) * 9 * (p9 / 10);
        if (r <= cnt) break;
        r -= cnt;
        pos += 9 * p9 * d;
        start *= 10;
        p9 *= 10;
        d++;
    }
    idx_t base = A031294_count7(start - 1);
    idx_t lo = start, hi = start * 10 - 1;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A031294_count7(mid) - base >= r) hi = mid;
        else lo = mid + 1;
    }
    idx_t x = lo;
    r -= A031294_count7(x - 1) - base;
    /* find r-th digit 7 in x from the most significant */
    idx_t div = p9;
    idx_t di = 0;
    for (idx_t i = 0; i < d; i++) {
        idx_t dig = (x / div) % 10;
        if (dig == 7) {
            r--;
            if (r == 0) { di = i; break; }
        }
        div /= 10;
    }
    return (seq_t)pos + (seq_t)((x - start) * d + di);
}
