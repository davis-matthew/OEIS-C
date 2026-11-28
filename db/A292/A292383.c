/*
 * A292383  Base-2 expansion of a(n) encodes the steps where numbers of the
 *          form 4k+3 are encountered when map x -> A252463(x) is iterated
 *          down to 1, starting from x=n.
 * https://oeis.org/A292383
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 0; for n > 1, a(n) = 2*a(A252463(n)) + [n == 3 (mod 4)]
 * Range:     u8 n <= 28, u16 n <= 60, u32 n <= 138, u64 n <= 316,
 *            u128 n <= 732, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t A292383_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    while (p > 2 && !is_prime((idx_t)p)) --p;
    return p;
}

static uint64_t A292383_A252463(uint64_t n)
{
    if (n == 1) return 1;
    if ((n & 1u) == 0) return n >> 1;
    uint64_t m = n, res = 1, p;
    for (p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            uint64_t b = A292383_prev_prime(p);
            while (m % p == 0) { m /= p; res *= b; }
        }
    }
    if (m > 1) res *= A292383_prev_prime(m);
    return res;
}

seq_t a(idx_t n)
{
    unsigned char bits[4096];
    int len = 0, i;
    uint64_t x = (uint64_t)n;
    while (x > 1 && len < 4096) {
        bits[len++] = (unsigned char)((x & 3u) == 3u);
        x = A292383_A252463(x);
    }
    seq_t result = 0;
    for (i = len - 1; i >= 0; --i) {
        result = result * 2 + (seq_t)bits[i];
    }
    return result;
}
