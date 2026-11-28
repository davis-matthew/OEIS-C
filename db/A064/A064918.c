/*
 * A064918  a(n) is the number of iterations of k -> A064916(k) to reach a
 *          prime, starting at n.
 * https://oeis.org/A064918
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of iterations of k -> A064916(k) = k/lpf(k) +
 *            lpf(k) - 1 needed to reach a prime starting at n (a(p) = 0);
 *            computed by direct iteration with trial division
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A064918_step(uint64_t n)
{
    uint64_t p = 0;
    if (n % 2ULL == 0) {
        p = 2ULL;
    } else {
        for (uint64_t i = 3; i * i <= n; i += 2) {
            if (n % i == 0) {
                p = i;
                break;
            }
        }
        if (p == 0)
            p = n;
    }
    return (n / p) + p - 1;
}

static bool A064918_isprime(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2ULL == 0) return n == 2;
    for (uint64_t i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)0;
    uint64_t k = (uint64_t)n;
    uint64_t count = 0;
    while (!A064918_isprime(k)) {
        k = A064918_step(k);
        count++;
    }
    return (seq_t)count;
}
