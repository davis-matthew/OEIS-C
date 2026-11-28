/*
 * A188836  Numbers n for which A188794(n)^2 = n.
 * https://oeis.org/A188836
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number n' = m^2 with A188794(m^2) = m (search over
 *            squares, using the A188794 definition)
 * Range:     u8 n <= 6, u16 n <= 41, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A188836_cnt(uint64_t N, uint64_t k)
{
    uint64_t c = 1; /* divisor N itself */
    if (N <= 1) return 0;
    for (uint64_t d = 2; d * d <= N; ++d) {
        if (N % d == 0) {
            if ((N - d) % k == 0) ++c;
            uint64_t co = N / d;
            if (co != d && co > 1 && (N - co) % k == 0) ++c;
        }
    }
    return c;
}

static bool A188836_ok(uint64_t m)
{
    uint64_t n = m * m;
    uint64_t cm = A188836_cnt(n - m, m);
    for (uint64_t k = 2; k < m; ++k) {
        if (A188836_cnt(n - k, k) >= cm) return false;
    }
    return true;
}

static uint64_t *A188836_cache = 0;
static size_t A188836_have = 0, A188836_cap = 0;
static uint64_t A188836_next_m = 2;

seq_t a(idx_t n)
{
    while (A188836_have < (size_t)n) {
        uint64_t m = A188836_next_m++;
        if (A188836_ok(m)) {
            if (A188836_have == A188836_cap) {
                A188836_cap = A188836_cap ? A188836_cap * 2 : 64;
                A188836_cache = (uint64_t *)realloc(A188836_cache, A188836_cap * sizeof(uint64_t));
            }
            A188836_cache[A188836_have++] = m * m;
        }
    }
    return (seq_t)A188836_cache[n - 1];
}
