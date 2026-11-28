/*
 * A368085  Square array read by ascending antidiagonals: row n is the
 *          trajectory of P under the 'Px+1' map, where P = n-th prime.
 * https://oeis.org/A368085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   row r: trajectory of P = prime(r) under x -> x/q (q the least prime < P dividing x), else
 *            P x + 1; ascending antidiagonals: position pos of antidiagonal s is row s-pos+1, column pos (exact)
 * Range:     u8 n <= 29, u16 n <= 135, u32 n <= 527, u64 n <= 2079,
 *            u128 n <= 8255, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t nth_prime_small(uint64_t i)
{
    uint64_t c = 0, p = 1;
    while (c < i) { p++; int pr = 1; for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; } c += pr; }
    return p;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0, t = 0;
    while (t < N) { s++; t += s; }
    uint64_t pos = N - (t - s), row = s - pos + 1, col = pos;
    uint64_t P = nth_prime_small(row);
    bn x = {0};
    bn_set_u64(&x, P);
    for (uint64_t step = 1; step < col; step++) {
        int div = 0;
        for (uint64_t i = 1;; i++) {
            uint64_t q = nth_prime_small(i);
            if (q >= P) break;
            if (bn_mod_u32(&x, (uint32_t)q) == 0) { bn_divmod_u32(&x, (uint32_t)q); div = 1; break; }
        }
        if (!div) { bn_mul_u64(&x, P); bn_add_u64(&x, 1); }
    }
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
