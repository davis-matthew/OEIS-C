/*
 * A162928  Primes of the form A056788(k)-2.
 * https://oeis.org/A162928
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct prime of the form k^k + (k-1)^(k-1) - 2,
 *            found by searching k = 2, 3, 4, ... (A056788(k) - 2)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static seq_t A162928_pow(seq_t base, idx_t e)
{
    seq_t r = 1;
    while (e) {
        if (e & 1) r *= base;
        base *= base;
        e >>= 1;
    }
    return r;
}

static seq_t A162928_found[64];
static idx_t A162928_cnt = 0;
static idx_t A162928_next_k = 2;

seq_t a(idx_t n)
{
    if (n < 1 || n > 64) return 0;
    while (A162928_cnt < n) {
        idx_t k = A162928_next_k++;
        seq_t v = A162928_pow((seq_t)k, k) + A162928_pow((seq_t)(k - 1), k - 1);
        v -= 2;
        if (is_prime_seq(v)) {
            A162928_found[A162928_cnt++] = v;
        }
    }
    return A162928_found[n - 1];
}
