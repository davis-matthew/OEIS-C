/*
 * A189817  Positions of 0 in A189816; complement of A189818.
 * https://oeis.org/A189817
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189816, where A189816 has
 *            a(1)=0, a(3k-2)=0, a(3k-1)=a(3k)=1-a(k). Found by binary search
 *            on a recursive zero-count
 * Range:     u8 n <= 141, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189816_a(idx_t n) {
    if (n == 1) return 0;
    switch (n % 3) {
        case 1: return 0;
        case 2: return 1 - A189816_a((n + 1) / 3);
        default: return 1 - A189816_a(n / 3);
    }
}

/* number of zeros among A189816(1..N) */
static idx_t A189817_zeros(idx_t N) {
    if (N == 0) return 0;
    idx_t m = N / 3;
    idx_t r = N % 3;
    idx_t z = m + 2 * (m - A189817_zeros(m));
    if (r >= 1) z++;
    if (r == 2 && A189816_a(m + 1) == 1) z++;
    return z;
}

seq_t a(idx_t n) {
    idx_t lo = 1, hi = 3 * n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A189817_zeros(mid) >= n) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
