/*
 * A031320  Position of n-th 7 in A031312.
 * https://oeis.org/A031320
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 7 in the concatenation of the
 *            odd numbers 1,3,5,7,9,11,...; computed by counting 7s in odd
 *            numbers <= X digit-position-wise, then binary searching X
 * Range:     u8 n <= 30, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* total count of digit 7 in all odd numbers m with 1 <= m <= X */
static seq_t A031320_cnt7(seq_t X)
{
    if (X == 0) return 0;
    seq_t total = (X + 3) / 10;      /* units digit */
    seq_t pw = 10;
    while (pw <= X) {
        seq_t cyc = pw * 10;
        seq_t q = (X + 1) / cyc;
        seq_t rem = (X + 1) % cyc;
        seq_t t = 0;
        if (rem > 7 * pw) {
            t = rem - 7 * pw;
            if (t > pw) t = pw;
        }
        total += q * (pw / 2) + t / 2;
        pw *= 10;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t pw = 1;           /* 10^(d-1) */
    seq_t digits_before = 0; /* digits of all odd numbers with fewer than d digits */
    unsigned d = 1;
    for (;;) {
        seq_t hi = pw * 10 - 1;
        if (N <= A031320_cnt7(hi)) break;
        seq_t count_e = (d == 1) ? (seq_t)5 : (seq_t)45 * (pw / 10);
        digits_before += count_e * (seq_t)d;
        pw *= 10;
        d++;
    }
    seq_t lo = pw, hi = pw * 10 - 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A031320_cnt7(mid) >= N) hi = mid; else lo = mid + 1;
    }
    seq_t X = lo;
    seq_t r = N - A031320_cnt7(X - 1);
    seq_t firstOdd = (d == 1) ? (seq_t)1 : pw + 1;
    seq_t before = digits_before + (seq_t)d * ((X - firstOdd) / 2);
    seq_t p = pw;
    seq_t idx = 0;
    while (p > 0) {
        idx++;
        if ((X / p) % 10 == 7) {
            if (r == 1) break;
            r--;
        }
        p /= 10;
    }
    return before + idx;
}
