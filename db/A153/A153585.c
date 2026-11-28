/*
 * A153585  Convolution triangle, A053121 * (A001405 * 0^(n-k)).
 * https://oeis.org/A153585
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A053121(n,k) * A001405(k), where A053121(n,k) =
 *            C(n,(n-k)/2) - C(n,(n-k)/2-1) for n-k even and 0 otherwise,
 *            A001405(k) = binomial(k, floor(k/2)); a(n) is the triangle T
 *            read by rows
 * Range:     u8 n <= 49, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A153585_central(idx_t k)
{
    /* binomial(k, floor(k/2)) via Pascal-style multiplicative update */
    idx_t h = k / 2;
    idx_t base = k - h;
    seq_t result = 1;
    for (idx_t i = 1; i <= h; i++) {
        uint64_t num = (uint64_t)(base + i);
        uint64_t den = (uint64_t)i;
        uint64_t x = num, y = den;
        while (y) { uint64_t t = x % y; x = y; y = t; }
        num /= x;
        den /= x;
        result = (result / (seq_t)den) * (seq_t)num;
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t m = n - r * (r + 1) / 2;

    seq_t *prev = mem_new(seq_t, (size_t)(r + 3));
    seq_t *curr = mem_new(seq_t, (size_t)(r + 3));
    prev[0] = 1;
    for (idx_t row = 1; row <= r; ++row) {
        for (idx_t col = 0; col <= row; ++col) {
            seq_t left = (col == 0) ? (seq_t)0 : prev[col - 1];
            seq_t right = prev[col + 1];
            curr[col] = left + right;
        }
        curr[row + 1] = 0;
        for (idx_t col = 0; col <= row + 1; ++col)
            prev[col] = curr[col];
    }
    seq_t cat = prev[m];
    mem_free(prev);
    mem_free(curr);
    if (cat == 0)
        return 0;
    return cat * A153585_central(m);
}
