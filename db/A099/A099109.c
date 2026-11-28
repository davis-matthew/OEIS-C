/*
 * A099109  Primes A005382(n) + A005384(n) - 1 with a twin prime A005382(n) +
 *          A005384(n) + 1.
 * https://oeis.org/A099109
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s-1 where s = A005382(k)+A005384(k), taken over k >= 3,
 *            such that s-1 and s+1 are both prime (found by search). The k=1
 *            and k=2 cases (twin primes 3,5 and 5,7) are the excluded trivial
 *            ones
 * Range:     u8 n <= 3, u16 n <= 39, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static bool pg_prime(seq_t x) {
    return is_prime_u64((uint64_t)x);
}

/* next prime p > x with 2p-1 prime (A005382) */
static seq_t A005382_next(seq_t x) {
    x++;
    while (1) {
        if (pg_prime(x) && pg_prime(2 * x - 1)) return x;
        x++;
    }
}

/* next prime p > x with 2p+1 prime (A005384) */
static seq_t A005384_next(seq_t x) {
    x++;
    while (1) {
        if (pg_prime(x) && pg_prime(2 * x + 1)) return x;
        x++;
    }
}

seq_t a(idx_t n) {
    seq_t x = 1, y = 1;
    idx_t k = 0, count = 0;
    while (1) {
        x = A005382_next(x);
        y = A005384_next(y);
        k++;
        if (k < 3) continue;
        seq_t s = x + y;
        if (pg_prime(s - 1) && pg_prime(s + 1)) {
            count++;
            if (count == n) return s - 1;
        }
    }
}
