/*
 * A030375  Position of n-th 1 in A030373.
 * https://oeis.org/A030375
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the base-4 concatenation
 *            of 1,2,3,... (A030373). Computed by binary search on the number
 *            x holding the n-th 1, counting digit 1 in 1..x by place value
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A030375_ones(idx_t M) {
    /* count of digit 1 in base-4 representations of 0..M */
    idx_t total = 0;
    idx_t p = 1;
    while (p <= M) {
        idx_t high = M / (p * 4);
        idx_t cur = (M / p) % 4;
        idx_t low = M % p;
        total += high * p;
        if (cur > 1) total += p;
        else if (cur == 1) total += low + 1;
        if (p > M / 4) break;
        p *= 4;
    }
    return total;
}

static idx_t A030375_digits(idx_t M) {
    /* total digits in base-4 representations of 1..M */
    idx_t total = 0;
    idx_t lo = 1;
    idx_t d = 1;
    while (lo <= M) {
        idx_t hi;
        int last = 0;
        if (lo > M / 4) { hi = M; last = 1; }
        else { hi = lo * 4 - 1; if (hi > M) hi = M; }
        total += (hi - lo + 1) * d;
        if (last) break;
        lo *= 4;
        d++;
    }
    return total;
}

seq_t a(idx_t n) {
    idx_t lo = 1, hi = 4 * n + 4;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A030375_ones(mid) >= n) hi = mid;
        else lo = mid + 1;
    }
    idx_t x = lo;
    idx_t k = n - A030375_ones(x - 1);
    idx_t base = A030375_digits(x - 1);

    int d = 0;
    idx_t pw = 1;
    {
        idx_t t = x;
        while (t > 0) { t /= 4; d++; }
        for (int i = 1; i < d; i++) pw *= 4;
    }
    for (int i = 0; i < d; i++) {
        idx_t digit = (x / pw) % 4;
        if (digit == 1) {
            k--;
            if (k == 0) return (seq_t)(base + (idx_t)i + 1);
        }
        pw /= 4;
    }
    return (seq_t)0;
}
