/*
 * A292381  Base-2 expansion of a(n) encodes the steps where numbers of the
 *          form 4k+1 are encountered when map x -> A252463(x) is iterated
 *          down to 1, starting from x=n.
 * https://oeis.org/A292381
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1; for n > 1, a(n) = 2*a(A252463(n)) + [n == 1 (mod 4)]
 * Range:     u8 n <= 18, u16 n <= 52, u32 n <= 130, u64 n <= 310,
 *            u128 n <= 718, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static idx_t A292381_prev_prime(idx_t n)
{
    idx_t p = n - 1;
    for (;; --p) {
        if (is_prime(p)) return p;
    }
}

static idx_t A292381_A252463(idx_t n)
{
    if (n == 1) return 1;
    if ((n & 1u) == 0) return n >> 1;
    uint64_t m = (uint64_t)n;
    uint64_t result = 1;
    uint64_t p = 3;
    while (p <= m / p) {
        if (m % p == 0) {
            uint64_t base = (uint64_t)A292381_prev_prime((idx_t)p);
            while (m % p == 0) {
                m /= p;
                result *= base;
            }
        }
        p += 2;
    }
    if (m > 1) result *= (uint64_t)A292381_prev_prime((idx_t)m);
    return (idx_t)result;
}

seq_t a(idx_t n)
{
    unsigned char bits[1024];
    int cnt = 0;
    idx_t x = n;
    while (x != 1 && cnt < 1024) {
        bits[cnt++] = (unsigned char)((x & 3u) == 1u);
        x = A292381_A252463(x);
    }
    seq_t res = 1;
    for (int i = cnt - 1; i >= 0; --i) {
        res = res * 2 + (seq_t)bits[i];
    }
    return res;
}
