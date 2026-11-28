/*
 * A265743  a(n) = number of terms of A005187 needed to sum to n using the
 *          greedy algorithm.
 * https://oeis.org/A265743
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0; a(n) = 1 + a(n - b) where b is the largest term of
 *            A005187 that is <= n (greedy); A005187(k) = Sum_{j>=0}
 *            floor(k/2^j)
 * Range:     u8 n <= 172, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A265743_A005187(seq_t k) {
    seq_t result = 0;
    while (k > 0) {
        result += k;
        k >>= 1;
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t r = (seq_t)n;
    seq_t count = 0;
    while (r > 0) {
        seq_t lo = 1, hi = r;
        while (lo < hi) {
            seq_t mid = lo + (hi - lo + 1) / 2;
            if (A265743_A005187(mid) <= r) lo = mid;
            else hi = mid - 1;
        }
        r -= A265743_A005187(lo);
        count++;
    }
    return count;
}
