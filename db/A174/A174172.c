/*
 * A174172  Partials sums of A001694.
 * https://oeis.org/A174172
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A001694(i); binary search for x =
 *            A001694(n), then sum of all powerful numbers <= x as Sum_{b
 *            squarefree} b^3 * m(m+1)(2m+1)/6, m = floor(sqrt(x/b^3))
 * Range:     u8 n <= 10, u16 n <= 82, u32 n <= 2627, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_squarefree_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_squarefree_u64.h"
#include "../utils/isqrt_u64.h"

static uint64_t A174172_count(uint64_t x) {
    uint64_t total = 0, b;
    for (b = 1; b * b * b <= x; b++)
        if (is_squarefree_u64(b))
            total += isqrt_u64(x / (b * b * b));
    return total;
}

seq_t a(idx_t n) {
    uint64_t lo = 1, hi = (uint64_t)n * (uint64_t)n, b;
    if (hi < 1) hi = 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A174172_count(mid) >= (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    seq_t sum = 0;
    for (b = 1; b * b * b <= lo; b++) {
        if (!is_squarefree_u64(b)) continue;
        uint64_t b3 = b * b * b;
        uint64_t m = isqrt_u64(lo / b3);
        seq_t mm = (seq_t)m;
        seq_t s = mm * (mm + 1) * (2 * mm + 1) / 6;
        sum += s * (seq_t)b3;
    }
    return sum;
}
