/*
 * A353575  Primepi based arithmetic derivative applied to the prime shadow of
 *          the primorial base exp-function: a(n) =
 *          A258851(A181819(A276086(n))).
 * https://oeis.org/A353575
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy, look
 * Formula:   a(n) = A258851(A181819(A276086(n))); if n = Sum_k
 *            d_k*(prime(k+1)#/prime(k+1)) in primorial base, then with m =
 *            Product_{d_k>0} prime(d_k), a(n) = Sum_{d_k>0} d_k * m /
 *            prime(d_k) (a(0) = 0)
 * Range:     u8 n <= 88, u16 n <= 4378, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/nth_prime.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    uint64_t digs[80];
    size_t cnt = 0;
    uint64_t rem = (uint64_t)n;
    uint64_t k = 1;
    while (rem > 0 && cnt < 80) {
        uint64_t p = nth_prime((idx_t)k);
        uint64_t d = rem % p;
        rem /= p;
        if (d > 0) digs[cnt++] = d;
        ++k;
    }

    seq_t m = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i)
        m = m * (seq_t)nth_prime((idx_t)digs[i]);

    seq_t result = (seq_t)0;
    for (size_t i = 0; i < cnt; ++i) {
        seq_t q = (seq_t)nth_prime((idx_t)digs[i]);
        result += (seq_t)digs[i] * (m / q);
    }
    return result;
}
