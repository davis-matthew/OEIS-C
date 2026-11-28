/*
 * A201652  A085623(n)/2.
 * https://oeis.org/A201652
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A085623(n)/2, where A085623(n) = number of i in [1,p-1]
 *            with i and its inverse mod p of opposite parity, p = prime(n)
 * Range:     u8 n <= 163, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t A201652_nth_prime(idx_t n)
{
    uint64_t cnt = 0, c = 1;
    while (cnt < n) {
        ++c;
        bool pr = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { pr = false; break; }
        }
        if (pr) ++cnt;
    }
    return c;
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)0;
    uint64_t p = A201652_nth_prime(n);
    uint64_t *inv = (uint64_t *)malloc((size_t)(p + 1) * sizeof(uint64_t));
    if (!inv) abort();
    inv[0] = 0;
    inv[1] = 1;
    uint64_t count = 0;
    for (uint64_t i = 2; i < p; ++i) {
        inv[i] = (p - (p / i) * inv[p % i] % p) % p;
    }
    for (uint64_t i = 1; i < p; ++i) {
        if ((inv[i] & 1) != (i & 1))
            ++count;
    }
    free(inv);
    return (seq_t)(count / 2);
}
