/*
 * A103386  Primes in A103376.
 * https://oeis.org/A103386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search over the terms of A103376 (b(1..9) = 1, b(k) = b(k-8) +
 *            b(k-9) for k > 9), which never decrease, and return the n-th
 *            distinct value that is prime
 * Range:     u8 n <= 10, u16 n <= 15, u32 n <= 23, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n)
{
    seq_t *buf;
    seq_t last = 0;
    seq_t result = 0;
    idx_t count = 0;
    idx_t k;
    int i;

    if (n < 1)
        return (seq_t)0;

    buf = mem_new(seq_t, 9);
    for (i = 0; i < 9; ++i)
        buf[i] = (seq_t)1;

    for (k = 10;; ++k) {
        seq_t v = buf[(k - 8) % 9] + buf[(k - 9) % 9];
        if (v < buf[(k - 1) % 9]) {
            /* wrapped around in a fixed-width seq_t */
            result = 0;
            break;
        }
        buf[k % 9] = v;
        if (v != last) {
            last = v;
            if (is_prime_seq(v)) {
                ++count;
                if (count == n) {
                    result = v;
                    break;
                }
            }
        }
    }
    mem_free(buf);
    return result;
}
