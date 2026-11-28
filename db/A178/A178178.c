/*
 * A178178  Primes of the form A177353(n) + 1 sorted with respect to
 *          increasing n.
 * https://oeis.org/A178178
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among the values A177353(k)+1, k = 1, 2, 3,
 *            ... (search in increasing k), where A177353(k) = k! mod (k^2+1)
 * Range:     u8 n <= 8, u16 n <= 40, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A177353_a(idx_t n)
{
    seq_t result = 1;
    seq_t mod = ((seq_t)n) * ((seq_t)n) + 1;
    for (idx_t i = 1; i <= n; ++i) {
        result = (result * (seq_t)i) % mod;
    }
    return result;
}

static bool A178178_isprime(seq_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0) return false;
    for (seq_t d = 3; d <= x / d; d += 2) {
        if (x % d == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    for (idx_t k = 1;; ++k) {
        seq_t v = A177353_a(k) + 1;
        if (A178178_isprime(v)) {
            ++count;
            if (count == n) return v;
        }
    }
}
