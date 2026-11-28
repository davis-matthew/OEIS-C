/*
 * A031291  Position of n-th 4 in A007376.
 * https://oeis.org/A031291
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = position of n-th 4 in the digit string
 *            0,1,2,...,9,10,11,... (A007376); computed by block counting plus
 *            binary search on the number containing it
 * Range:     u8 n <= 22, u16 n <= 6563, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A031291_p10(int e) {
    seq_t r = 1;
    for (int i = 0; i < e; i++) r *= 10;
    return r;
}

/* number of digit 4 in all of 1..x */
static seq_t A031291_count4(seq_t x) {
    seq_t cnt = 0;
    seq_t p = 1;
    while (p <= x) {
        seq_t high = x / (p * 10);
        seq_t cur = (x / p) % 10;
        seq_t low = x % p;
        cnt += high * p;
        if (cur > 4) cnt += p;
        else if (cur == 4) cnt += low + 1;
        p *= 10;
    }
    return cnt;
}

seq_t a(idx_t n) {
    if (n == 1) return 4;
    seq_t k = (seq_t)n - 1;
    seq_t pos = 10;
    int d = 2;
    while (1) {
        seq_t c = A031291_p10(d - 1) + (seq_t)(d - 1) * 9 * A031291_p10(d - 2);
        if (k <= c) break;
        k -= c;
        pos += (seq_t)d * 9 * A031291_p10(d - 1);
        d++;
    }
    seq_t start = A031291_p10(d - 1);
    seq_t base = A031291_count4(start - 1);
    seq_t lo = start, hi = start * 10 - 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031291_count4(mid) - base >= k) hi = mid;
        else lo = mid + 1;
    }
    seq_t x = lo;
    seq_t before = A031291_count4(x - 1) - base;
    seq_t r = k - before;
    seq_t res = pos + (x - start) * (seq_t)d;
    for (int i = d - 1; i >= 0; i--) {
        seq_t dig = (x / A031291_p10(i)) % 10;
        if (dig == 4) {
            r--;
            if (r == 0) return res;
        }
        res++;
    }
    return res;
}
