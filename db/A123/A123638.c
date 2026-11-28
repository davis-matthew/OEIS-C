/*
 * A123638  Consider the 2^n compositions of n and count only those ending in
 *          an odd part with row sum A001045.
 * https://oeis.org/A123638
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + floor((n-1)/2) + Sum_{i=1..n-2}
 *            i*ceil((i+1)/2)*(i+1)^(n-2-i)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 17, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"

seq_t a(idx_t n)
{
    seq_t sum = (seq_t)1 + (seq_t)((n - 1) / 2);
    for (idx_t i = 1; i + 2 <= n; ++i) {
        seq_t p = ipow((seq_t)(i + 1), (seq_t)(n - 2 - i));
        seq_t odd = (seq_t)((i + 2) / 2);
        sum += (seq_t)i * odd * p;
    }
    return sum;
}
