/*
 * A031315  Position of n-th 2 in A031312.
 * https://oeis.org/A031315
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in the concatenation of the
 *            odd numbers 1,3,5,7,...; computed by binary search on G(x) =
 *            number of 2s in the odd numbers <= x, then locating the digit
 * Range:     u8 n <= 14, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of digit 2s written in the odd numbers <= x (2 never occurs in the units place) */
static seq_t A031315_G(seq_t x)
{
    seq_t total = 0;
    seq_t p = 10;
    while (p <= x) {
        seq_t q = x / p;
        seq_t dig = q % 10;
        seq_t low = x % p;
        seq_t h = q / 10;
        total += h * (p / 2);
        if (dig > 2) total += p / 2;
        else if (dig == 2) total += (low + 1) / 2;
        if (p > x / 10) break;
        p *= 10;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t lo = 0, hi = 1;
    int guard = 0;
    while (A031315_G(hi) < N && guard < 200) {
        hi = hi * 2 + 1;
        guard++;
    }
    /* smallest x with G(x) >= N */
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031315_G(mid) >= N) hi = mid;
        else lo = mid + 1;
    }
    seq_t m = lo;
    seq_t r = N - A031315_G(m - 1); /* rank of the 2 inside m (from left) */

    /* digits before m */
    seq_t before = 0;
    seq_t d = 1;
    for (seq_t p = 1; p <= m; d++) {
        seq_t l = p;
        seq_t h;
        if (m / p >= 10) h = p * 10 - 1;
        else h = m - 1;
        if (m >= 1 && h >= l) {
            seq_t cnt = (h + 1) / 2 - l / 2;
            before += d * cnt;
        }
        if (m / p < 10) break;
        p *= 10;
    }

    /* number of digits in m and highest power */
    seq_t pw = 1;
    seq_t len = 1;
    while (m / pw >= 10) { pw *= 10; len++; }

    seq_t idx = 0;
    seq_t seen = 0;
    while (1) {
        seq_t dg = (m / pw) % 10;
        idx++;
        if (dg == 2) {
            seen++;
            if (seen == r) break;
        }
        if (pw == 1) break;
        pw /= 10;
    }
    return before + idx;
}
