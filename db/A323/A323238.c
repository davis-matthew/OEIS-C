/*
 * A323238  Lexicographically earliest sequence such that for all i, j, a(i) =
 *          a(j) => f(i) = f(j), where f(n) = A291750(n) for all n, except for
 *          odd numbers n > 1, f(n) = 0.
 * https://oeis.org/A323238
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth string of f, i.e. a(n) = number of
 *            distinct values among f(1..m), where m is the first index with
 *            f(m) = f(n); f(n) = A291750(n) for n = 1 and even n, f(n) = 0
 *            for odd n > 1. Computed by a hash scan
 * Range:     u8 n <= 639, u16 n <= 53060, u32 n <= 52519, u64 n <= 52747,
 *            u128 n <= 53578, big n <= 53821
 * Validated: full, timeout, 53821 terms through n = 53821 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A323238_f(uint64_t n) {
    if (n > 1 && (n & 1)) return 0;
    uint64_t m = n, x = 1, y = 1;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            for (uint64_t i = 1; i < e; i++) x *= p;
            y *= (p + 1);
        }
    }
    if (m > 1) y *= (m + 1);
    uint64_t s = x + y;
    return (s * s + 2 - x - 3 * y) / 2;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t size = 16;
    while (size < 2 * N + 2) size <<= 1;
    uint64_t *keys = (uint64_t *)calloc((size_t)size, sizeof(uint64_t));
    uint64_t *ids = (uint64_t *)calloc((size_t)size, sizeof(uint64_t));
    uint64_t cnt = 0, result = 0;
    for (uint64_t m = 1; m <= N; m++) {
        uint64_t k = A323238_f(m) + 1;
        uint64_t h = (k * 0x9E3779B97F4A7C15ULL) >> 20;
        h &= (size - 1);
        while (keys[h] != 0 && keys[h] != k) h = (h + 1) & (size - 1);
        uint64_t id;
        if (keys[h] == 0) {
            keys[h] = k;
            ids[h] = ++cnt;
        }
        id = ids[h];
        if (m == N) result = id;
    }
    free(keys);
    free(ids);
    return (seq_t)result;
}
