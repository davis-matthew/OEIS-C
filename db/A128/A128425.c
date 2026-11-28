/*
 * A128425  Primes in A000933.
 * https://oeis.org/A128425
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th distinct prime value of A000933(m) =
 *            ceiling((m-3)*(m-4)/12), taken in increasing order (found by
 *            scanning m and testing primality)
 * Range:     u8 n <= 5, u16 n <= 42, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static seq_t A000933_a(idx_t n)
{
    if (n < 3) {
        return 0;
    }
    seq_t nm3 = (seq_t)(n - 3);
    seq_t nm4 = (seq_t)(n - 4);
    seq_t product = nm3 * nm4;
    return (product + 11) / 12;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t last = 0;
    for (idx_t m = 3;; m++) {
        seq_t v = A000933_a(m);
        if (v == last) {
            continue;
        }
        last = v;
        if (v >= 2 && is_prime_seq(v)) {
            count++;
            if (count == n) {
                return v;
            }
        }
    }
}
