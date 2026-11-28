/*
 * A190376  a(n) = sum (in ordinary arithmetic) of A067399(k), for k from 2^n
 *          to 2^(n+1)-1.
 * https://oeis.org/A190376
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = sum_{k=2^n}^{2^(n+1)-1} A067399(k); A067399(k) = number
 *            of d such that k is an OR of left-shifts of d. Computed by
 *            counting, for each d, the distinct ORs of shift subsets that
 *            have top bit n
 * Range:     u8 n <= 5, u16 n <= 12, u32 n <= 19, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t size = (uint64_t)1 << N;
    uint64_t *arr = (uint64_t *)malloc(size * sizeof(uint64_t));
    uint32_t *seen = (uint32_t *)calloc(size, sizeof(uint32_t));
    uint64_t total = 0;
    uint64_t top = size;
    for (uint64_t d = 1; d < 2 * size; ++d) {
        int j = 63 - __builtin_clzll(d);
        uint64_t m = N - (uint64_t)j;       /* free shifts 0..m-1, shift m is forced */
        uint64_t cnt = (uint64_t)1 << m;
        uint32_t stamp = (uint32_t)d;
        arr[0] = 0;
        for (uint64_t T = 0; T < cnt; ++T) {
            if (T) arr[T] = arr[T & (T - 1)] | (d << __builtin_ctzll(T));
            uint64_t k = arr[T] | (d << m);
            uint64_t idx = k - top;
            if (seen[idx] != stamp) { seen[idx] = stamp; ++total; }
        }
    }
    free(arr);
    free(seen);
    return (seq_t)total;
}
