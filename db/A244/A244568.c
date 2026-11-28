/*
 * A244568  Smallest value s such that n is in the trajectory of the 'Reverse
 *          and Add!' sequence starting with s.
 * https://oeis.org/A244568
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   not stated
 * Range:     u8 n <= 133, u16 n <= 10530, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20001 terms through n = 20000 (2026-11-20)
 * Helpers:   reverse_digits_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Computation by brute‑force search of forward Reverse‑and‑Add trajectories up to n */
#include <stdint.h>
#include <stdbool.h>
#include "../utils/reverse_digits_idx.h"

seq_t a(idx_t n)
{
    if (n == (idx_t)0) return (seq_t)0;   /* a(0) = 0 */

    for (idx_t s = 0; s <= n; ++s)
    {
        if (s == 0) continue;  /* 0 only reaches 0 */

        seq_t cur = (seq_t)s;

        if (cur == (seq_t)n) return (seq_t)s;

        while (cur < (seq_t)n)
        {
            idx_t revi = reverse_digits_idx((idx_t)cur);
            cur = cur + (seq_t)revi;
            if (cur == (seq_t)n) return (seq_t)s;
        }
    }

    /* fallback – should not be reached */
    return (seq_t)n;
}
