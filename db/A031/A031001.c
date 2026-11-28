/*
 * A031001  Position of n-th 2 in A030998.
 * https://oeis.org/A031001
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index in A030998 of the n-th digit 2 (A030998 = base-7
 *            Champernowne digits, index 0 is the leading "0"). Computed by
 *            binary search on M using a closed-form count of 2s in the base-7
 *            digits of 0..M
 * Range:     u8 n <= 35, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A031001_count2(idx_t M)
{
    idx_t cnt = 0;
    idx_t p = 1;
    while (p <= M) {
        idx_t high = M / (p * 7);
        idx_t cur = (M / p) % 7;
        idx_t low = M % p;
        cnt += high * p;
        if (cur > 2) cnt += p;
        else if (cur == 2) cnt += low + 1;
        if (p > M / 7) break;
        p *= 7;
    }
    return cnt;
}

/* total digits of base-7 numbers 1..M */
static idx_t A031001_digits(idx_t M)
{
    idx_t total = 0, lo = 1;
    idx_t d = 1;
    while (lo <= M) {
        idx_t hi = lo * 7 - 1;
        if (hi > M) hi = M;
        total += (hi - lo + 1) * d;
        lo *= 7;
        d++;
    }
    return total;
}

seq_t a(idx_t n)
{
    idx_t lo = 1, hi = 7 * n + 7;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A031001_count2(mid) >= n) hi = mid;
        else lo = mid + 1;
    }
    idx_t M = lo;
    idx_t k = n - A031001_count2(M - 1);   /* k-th 2 within M's digits */
    idx_t base = A031001_digits(M - 1) + 1;

    int digs[70];
    int len = 0;
    idx_t t = M;
    while (t > 0) {
        digs[len++] = (int)(t % 7);
        t /= 7;
    }
    idx_t seen = 0;
    for (int j = 0; j < len; j++) {
        if (digs[len - 1 - j] == 2) {
            seen++;
            if (seen == k)
                return (seq_t)(base + (idx_t)j);
        }
    }
    return (seq_t)0;
}
