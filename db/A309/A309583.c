/*
 * A309583  Numbers k with 1 zero in a fundamental period of A000129 mod k.
 * https://oeis.org/A309583
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that, with m the least m>0 where
 *            A000129(m) == 0 (mod k), A000129(m+1) == 1 (mod k) (search over
 *            k)
 * Range:     u8 n <= 75, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int pell_one_zero(uint64_t k)
{
    uint64_t one = 1 % k;
    uint64_t x = 0, y = one, t;
    do {
        t = (2 * y + x) % k;
        x = y;
        y = t;
    } while (x != 0);
    return y == one;
}

seq_t a(idx_t n)
{
    static uint64_t *cache = NULL;
    static idx_t cnt = 0, cap = 0;
    static uint64_t next_k = 1;

    while (cnt < n) {
        if (pell_one_zero(next_k)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                cache = (uint64_t *)realloc(cache, (size_t)cap * sizeof(uint64_t));
            }
            cache[cnt++] = next_k;
        }
        next_k++;
    }
    return (seq_t)cache[n - 1];
}
