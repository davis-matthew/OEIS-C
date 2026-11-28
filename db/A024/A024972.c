/*
 * A024972  a(n) = position of n^3 + (n+1)^3 + (n+2)^3 in A003072.
 * https://oeis.org/A024972
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of m <= n^3+(n+1)^3+(n+2)^3 that are sums of 3
 *            positive cubes (A003072); computed by a bitset sieve
 * Range:     u8 n <= 7, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

seq_t a(idx_t n) {
    if (n < 1) return 0;
    uint64_t N = (uint64_t)n;
    uint64_t v = N * N * N + (N + 1) * (N + 1) * (N + 1) + (N + 2) * (N + 2) * (N + 2);
    size_t words = (size_t)(v / 64 + 1);
    uint64_t *bits = (uint64_t *)calloc(words, sizeof(uint64_t));
    if (!bits) return 0;
    uint64_t x, y, z, cnt = 0;
    for (x = 1; 3 * x * x * x <= v; x++) {
        uint64_t x3 = x * x * x;
        for (y = x; x3 + 2 * y * y * y <= v; y++) {
            uint64_t s2 = x3 + y * y * y;
            for (z = y;; z++) {
                uint64_t s = s2 + z * z * z;
                if (s > v) break;
                bits[s >> 6] |= (uint64_t)1 << (s & 63);
            }
        }
    }
    size_t i;
    for (i = 0; i < words; i++) {
        uint64_t w = bits[i];
        while (w) { w &= w - 1; cnt++; }
    }
    free(bits);
    return (seq_t)cnt;
}
