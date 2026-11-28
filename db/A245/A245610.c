/*
 * A245610  Permutation of natural numbers: a(n) = A048673(A244319(n)).
 * https://oeis.org/A245610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A048673(A244319(n)), where A048673(m) = (A003961(m)+1)/2,
 *            A244319(1)=1, A244319(2n)=A003961(1+A244319(A064989(2n-1))),
 *            A244319(2n+1)=1+A003961(A244319(A064989(2n+1)-1))
 * Range:     u8 n <= 11, u16 n <= 83, u32 n <= 1786, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10001 terms through n = 10001 (2026-11-26)
 * Helpers:   is_prime_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/next_prime.h"

static uint64_t A244319_prev_prime(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !is_prime_u64(q)) --q;
    return q;
}

static uint64_t A244319_A064989(uint64_t n)
{
    uint64_t r = 1;
    while (n % 2 == 0) n /= 2;
    for (uint64_t p = 3; p * p <= n; p += 2) {
        if (n % p == 0) {
            uint64_t q = A244319_prev_prime(p);
            while (n % p == 0) {
                n /= p;
                r *= q;
            }
        }
    }
    if (n > 1) r *= A244319_prev_prime(n);
    return r;
}

static seq_t A244319_A003961(seq_t m)
{
    seq_t result = 1;
    uint64_t p = 2;
    while ((seq_t)p * (seq_t)p <= m) {
        if (m % p == 0) {
            seq_t q = (seq_t)next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= q;
            }
        }
        p += (p == 2) ? 1 : 2;
    }
    if (m > 1) {
        result *= (seq_t)next_prime((uint64_t)m);
    }
    return result;
}

static seq_t A244319_a(uint64_t n)
{
    if (n <= 1) return (seq_t)1;
    if (n % 2 == 0) {
        uint64_t m = A244319_A064989(n - 1);
        seq_t v = A244319_a(m);
        return A244319_A003961(v + 1);
    } else {
        uint64_t m = A244319_A064989(n) - 1;
        seq_t v = A244319_a(m);
        return A244319_A003961(v) + 1;
    }
}

static seq_t A048673_a(seq_t m)
{
    if (m == 1) return (seq_t)1;
    return (A244319_A003961(m) + (seq_t)1) / (seq_t)2;
}

seq_t a(idx_t n)
{
    return A048673_a(A244319_a((uint64_t)n));
}
