/*
 * A399376  a(n) = A028233(A327859(n)).
 * https://oeis.org/A399376
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A028233(A327859(n)) = p^d, where d is the least
 *            significant nonzero digit of n' (arithmetic derivative) in
 *            primorial base and p is the prime at that digit's position;
 *            a(0)=a(1)=1
 * Range:     u8 n <= 19, u16 n <= 595, u32 n <= 935, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)1;

    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);

    unsigned __int128 m = 0;
    for (size_t i = 0; i < cnt; ++i)
        m += ((unsigned __int128)n / pr[i]) * ex[i];

    if (m == 0)
        return (seq_t)1;

    uint64_t p = 2;
    while (m != 0) {
        uint64_t digit = (uint64_t)(m % p);
        if (digit != 0) {
            seq_t r = 1;
            for (uint64_t k = 0; k < digit; ++k)
                r *= (seq_t)p;
            return r;
        }
        m /= p;
        p = next_prime(p);
    }
    return (seq_t)1;
}
