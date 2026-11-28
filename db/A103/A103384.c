/*
 * A103384  Primes in A103374.
 * https://oeis.org/A103384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search over A103374, where A103374(1..7) = 1 and A103374(n) =
 *            A103374(n-6) + A103374(n-7) for n > 7. Keep the distinct primes
 *            in increasing order. The sequence never decreases, so equal
 *            values appear next to each other and are skipped
 * Range:     u8 n <= 10, u16 n <= 22, u32 n <= 31, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n)
{
    seq_t w[7];
    seq_t last = (seq_t)0;
    idx_t found = 0;
    int i;

    if (n < 1)
        return (seq_t)0;

    for (i = 0; i < 7; i++)
        w[i] = (seq_t)1;

    for (;;) {
        seq_t nx = w[0] + w[1];
        /* The true sum is at least w[1]. A smaller result means the
           fixed-width seq_t overflowed. */
        if (nx < w[1])
            return (seq_t)0;
        for (i = 0; i < 6; i++)
            w[i] = w[i + 1];
        w[6] = nx;
        if (nx > last) {
            last = nx;
            if (is_prime_seq(nx)) {
                found++;
                if (found == n)
                    return nx;
            }
        }
    }
}
