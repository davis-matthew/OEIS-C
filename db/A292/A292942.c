/*
 * A292942  a(n) = A292941(A163511(n)).
 * https://oeis.org/A292942
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A292941(A163511(n)); computed as sum_{i} [x_i == 1 (mod
 *            6)]*2^i + 2^L along the A252463 chain from x_0 = A163511(n)
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static const uint32_t A292942_primes[20] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71
};

static uint64_t A292942_g(uint64_t n)
{
    if (n == 0) return 1;
    if (n == 1) return 2;
    unsigned pos[64];
    unsigned cnt = 0, bitpos = 1;
    uint64_t tmp = n;
    while (tmp) {
        if (tmp & 1u) pos[cnt++] = bitpos;
        ++bitpos;
        tmp >>= 1;
    }
    uint64_t result = A292942_primes[cnt - 1];
    unsigned prev = 0;
    for (unsigned i = 0; i < cnt; ++i) {
        unsigned ex = pos[i] - prev - 1;
        for (unsigned e = 0; e < ex; ++e) result *= A292942_primes[i];
        prev = pos[i];
    }
    return result;
}

static uint64_t A292942_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    while (!is_prime((idx_t)p)) --p;
    return p;
}

static uint64_t A292942_step(uint64_t n)
{
    if (n == 1) return 1;
    if ((n & 1u) == 0) return n >> 1;
    uint64_t m = n, result = 1;
    uint64_t p = 3;
    while (p <= m / p) {
        if (m % p == 0) {
            uint64_t base = A292942_prev_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= base;
            }
        }
        p += 2;
    }
    if (m > 1) result *= A292942_prev_prime(m);
    return result;
}

seq_t a(idx_t n)
{
    seq_t r = 0;
    seq_t pw = 1;
    uint64_t x = A292942_g((uint64_t)n);
    while (x > 2) {
        if (x % 6 == 1) r += pw;
        pw *= 2;
        x = A292942_step(x);
    }
    if (x == 2) r += pw;
    return r;
}
