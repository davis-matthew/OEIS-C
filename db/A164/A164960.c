/*
 * A164960  The minimum number of steps needed to generate prime(n) under the
 *          map x -> A060264(x) starting from any x taken from {2,3} or from
 *          A164333.
 * https://oeis.org/A164960
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. a(n) = 0 if prime(n) is 2, 3 or in A164333. Otherwise
 *            a(n) = 1 + min of the step count over the primes x with
 *            A060264(x) = prime(n), i.e. the primes x in [(prevprime(p)+1)/2,
 *            (p-1)/2], where p = prime(n)
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t A164960_steps(uint64_t p)
{
    if (p <= 3) return 0;
    uint64_t q = p - 1;
    while (!is_prime((idx_t)q)) q--;
    uint64_t L = (q + 1) / 2;
    uint64_t R = (p - 1) / 2;
    bool found = false;
    uint64_t best = 0;
    for (uint64_t x = L; x <= R; x++) {
        if (is_prime((idx_t)x)) {
            uint64_t s = A164960_steps(x);
            if (!found || s < best) { best = s; found = true; }
        }
    }
    if (!found) return 0;   /* p is in A164333 */
    return best + 1;
}

seq_t a(idx_t n)
{
    uint64_t p = 2;
    idx_t count = 1;
    while (count < n) {
        p += (p == 2) ? 1 : 2;
        if (is_prime((idx_t)p)) count++;
    }
    return (seq_t)A164960_steps(p);
}
