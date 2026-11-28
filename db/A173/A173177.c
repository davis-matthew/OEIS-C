/*
 * A173177  a(n) = (3 * A034936(n) + 1) / 2.
 * https://oeis.org/A173177
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (3*A034936(n) + 1)/2, where A034936(n) is the n-th k such
 *            that 3*k+4 is prime (found by incremental search)
 * Range:     u8 n <= 25, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static seq_t A034936_a(idx_t n)
{
    static idx_t last_n = 0;
    static seq_t last_k = 0;
    if (n < last_n || last_n == 0) {
        last_n = 0;
        last_k = 0;
    }
    while (last_n < n) {
        last_k++;
        if (is_prime_seq(last_k * 3 + 4)) last_n++;
    }
    return last_k;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    return (A034936_a(n) * 3 + 1) / 2;
}
