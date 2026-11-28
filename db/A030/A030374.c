/*
 * A030374  Position of n-th 0 in A030373.
 * https://oeis.org/A030374
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the base-4 Champernowne digit
 *            string (A030373); computed by locating the digit-length block,
 *            then binary-searching for the number containing the n-th zero
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* zeros (in non-leading positions) among d-digit base-4 numbers in [4^(d-1), x) */
static idx_t A030374_zc(idx_t x, int d) {
    idx_t total = 0;
    idx_t pw = 1;
    for (int p = 0; p <= d - 2; ++p) {
        idx_t high = x / (pw * 4);
        idx_t cur = (x / pw) % 4;
        idx_t low = x % pw;
        total += high * pw + (cur == 0 ? low : pw);
        pw *= 4;
    }
    /* subtract count for [0, 4^(d-1)): (d-1) positions each 4^(d-2) */
    idx_t base = 1;
    for (int i = 0; i < d - 2; ++i) base *= 4;
    return total - (idx_t)(d - 1) * base;
}

seq_t a(idx_t n) {
    idx_t k = n;
    idx_t prior = 3;      /* digits in 1-digit numbers */
    int d = 2;
    idx_t p4 = 4;         /* 4^(d-1) */
    while (1) {
        idx_t zb = (idx_t)(d - 1) * 3 * (p4 / 4);
        if (k <= zb) break;
        k -= zb;
        prior += 3 * p4 * (idx_t)d;
        ++d;
        p4 *= 4;
    }
    idx_t lo = p4, hi = p4 * 4 - 1;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A030374_zc(mid + 1, d) >= k) hi = mid;
        else lo = mid + 1;
    }
    idx_t m = lo;
    idx_t r = k - A030374_zc(m, d);
    idx_t start = prior + (m - p4) * (idx_t)d + 1;
    idx_t pw = p4;
    for (int i = 0; i < d; ++i) {
        idx_t digit = (m / pw) % 4;
        if (digit == 0) {
            if (--r == 0) return (seq_t)(start + (idx_t)i);
        }
        pw /= 4;
    }
    return (seq_t)0;
}
