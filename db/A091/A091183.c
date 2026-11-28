/*
 * A091183  Index of first occurrence of n in A091182.
 * https://oeis.org/A091183
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 such that A091182(k) = n; found by
 *            incremental search
 * Range:     u8 n <= 4, u16 n <= 21, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static idx_t A091182_count(idx_t n)
{
    idx_t count = 0;
    idx_t half = n / 2;
    for (idx_t y = 1; y <= half; ++y) {
        idx_t x = n - y;
        seq_t prod = (seq_t)x * (seq_t)y;
        if (is_prime_seq(prod - 1) && is_prime_seq(prod + 1))
            ++count;
    }
    return count;
}

#define A091183_CACHE 256

seq_t a(idx_t n)
{
    static idx_t first[A091183_CACHE];
    static idx_t next_k = 1;

    if (n >= A091183_CACHE) {
        for (idx_t k = 1;; ++k)
            if (A091182_count(k) == n) return (seq_t)k;
    }
    while (first[n] == 0) {
        idx_t k = next_k++;
        idx_t c = A091182_count(k);
        if (c < A091183_CACHE && first[c] == 0)
            first[c] = k;
    }
    return (seq_t)first[n];
}
