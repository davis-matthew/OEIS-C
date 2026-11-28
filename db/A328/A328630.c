/*
 * A328630  a(n) is the number of prime factors in A328624(n), counted with
 *          multiplicity.
 * https://oeis.org/A328630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001222(A328624(n)) = Sum_k e_k, where n = Sum
 *            d_k*prime(k)#/prime(k+1)... in primorial base (radix
 *            prime(k+1)), e_0 = d_0, e_k = d_k*(1+d_{k-1}) mod prime(k+1)
 * Range:     u8 n <= 30030, u16 n <= 30030, u32 n <= 30030, u64 n <= 30030,
 *            u128 n <= 30030, big any n
 * Validated: full, pass, 30031 terms through n = 30030 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static const uint32_t A328630_pr[20] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
    31, 37, 41, 43, 47, 53, 59, 61, 67, 71
};

seq_t a(idx_t n)
{
    uint64_t v = (uint64_t)n;
    uint64_t prev = 0;
    uint64_t total = 0;
    size_t k = 0;
    while (v != 0 && k < 20) {
        uint64_t d = v % A328630_pr[k];
        v /= A328630_pr[k];
        uint64_t e = (k == 0) ? d : (d * (prev + 1)) % A328630_pr[k];
        total += e;
        prev = d;
        ++k;
    }
    return (seq_t)total;
}
