/*
 * A093688  Numbers m such that all divisors of m, excluding the divisor 1,
 *          have an even number of 1's in their binary expansions.
 * https://oeis.org/A093688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) is the n‑th integer m such that every divisor d>1 of m has
 *            an even number of 1's in its binary expansion (search method,
 *            only odd m are tested)
 * Range:     u8 n <= 13, u16 n <= 1261, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-20)
 * Helpers:   ipow_i32, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/ipow_i32.h"
#include "../utils/mem.h"

/* Floor square root by binary search */
static inline seq_t floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

/* Test whether x has an even popcount */
static bool popcount_even(seq_t x)
{
    unsigned ones = 0;
    while (x) {
        ones ^= (unsigned)(x & 1);
        x >>= 1;
    }
    return ones == 0;
}

/* Test whether m satisfies the definition */
static bool is_valid(seq_t m)
{
    if (m == 1) return true;            /* 1 is trivially valid */

    /* m itself must be evil */
    if (!popcount_even(m)) return false;

    /* For odd m all divisors are odd; skip even divisors entirely. */
    seq_t sqrt_m = floor_sqrt(m);

    for (seq_t d = 3; d <= sqrt_m; d += 2) {
        if (m % d == 0) {
            if (!popcount_even(d)) return false;
            seq_t d2 = m / d;
            if (d2 != d && !popcount_even(d2)) return false;
        }
    }
    return true;
}

/* Return the nth term of the sequence (a(1)=1) */
seq_t a(idx_t n)
{
    if (n == 0) return 0;   /* undefined for 0, return 0 */

    static seq_t *seq = NULL;
    static size_t seq_len = 0;
    static size_t seq_cap = 0;
    static seq_t next_candidate = 1;

    while (seq_len < n) {
        if (is_valid(next_candidate)) {
            if (seq_len >= seq_cap) {
                seq_cap = seq_cap ? seq_cap * 2 : 64;
                seq = mem_resize(seq_t, seq, seq_cap);
            }
            seq[seq_len++] = next_candidate;
        }

        /* Increment to the next odd integer */
        if (next_candidate == 1)
            next_candidate = 3;
        else
            next_candidate += 2;
    }

    return seq[n - 1];
}
