/*
 * A131808  Partial sums of A131378.
 * https://oeis.org/A131808
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=0..n} (pi(k) mod 2), where pi(k) is the number of
 *            primes <= k (A131378(k) = pi(k) mod 2)
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    size_t sz = (size_t)n + 1;
    unsigned char *comp = (unsigned char *)calloc(sz + 1, 1);
    if (!comp) return (seq_t)0;
    seq_t sum = 0;
    unsigned par = 0;
    for (size_t i = 2; i < sz; ++i) {
        if (!comp[i]) {
            par ^= 1u;
            if (i <= (sz - 1) / i) {
                for (size_t j = i * i; j < sz; j += i) comp[j] = 1;
            }
        }
        if (par) sum += 1;
    }
    free(comp);
    return sum;
}
