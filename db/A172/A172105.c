/*
 * A172105  Numbers k such that k-th partial sum of A167020 - k-th partial sum
 *          of A167021 = 0 (or A172103(k) - A172104(k) = 0).
 * https://oeis.org/A172105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k >= 1 with sum_{j=1..k} [6j-1 prime] = sum_{j=1..k}
 *            [6j+1 prime]; found by a linear search
 * Range:     u8 n <= 9, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    static idx_t terms[64];
    static unsigned cnt = 0;
    static idx_t k = 0;          /* last k examined */
    static long long diff = 0;   /* running difference of the partial sums */
    const idx_t LIMIT = 2000000; /* no further terms are known past 38 */

    if (n == 0) return (seq_t)0;
    while (cnt < n && cnt < 64 && k < LIMIT) {
        k++;
        if (is_prime((idx_t)(6 * k - 1))) diff++;
        if (is_prime((idx_t)(6 * k + 1))) diff--;
        if (diff == 0) terms[cnt++] = k;
    }
    if (n <= cnt) return (seq_t)terms[n - 1];
    return (seq_t)0;
}
