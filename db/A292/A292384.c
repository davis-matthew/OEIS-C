/*
 * A292384  a(1) = 1; for n > 1, a(n) = 4*a(A252463(n)) + (n mod 4).
 * https://oeis.org/A292384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1; for n > 1, a(n) = 4*a(A252463(n)) + (n mod 4), where
 *            A252463(2m)=m, A252463(2m+1)=prod p^e -> prevprime(p)^e
 * Range:     u8 n <= 6, u16 n <= 18, u32 n <= 52, u64 n <= 130, u128 n <= 310,
 *            big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t A292384_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    while (!is_prime((idx_t)p)) --p;
    return p;
}

static uint64_t A292384_step(uint64_t n)
{
    if (n == 1u) return 1u;
    if ((n & 1u) == 0u) return n >> 1;
    uint64_t m = n, result = 1u;
    uint64_t p = 3u;
    while (p <= m / p)
    {
        if (m % p == 0u)
        {
            uint64_t pp = A292384_prev_prime(p);
            while (m % p == 0u)
            {
                m /= p;
                result *= pp;
            }
        }
        p += 2u;
    }
    if (m > 1u) result *= A292384_prev_prime(m);
    return result;
}

seq_t a(idx_t n)
{
    unsigned char res[256];
    int k = 0;
    uint64_t x = (uint64_t)n;
    while (x != 1u && k < 256)
    {
        res[k++] = (unsigned char)(x & 3u);
        x = A292384_step(x);
    }
    seq_t r = (seq_t)1;
    while (k > 0)
    {
        --k;
        r = r * (seq_t)4 + (seq_t)res[k];
    }
    return r;
}
