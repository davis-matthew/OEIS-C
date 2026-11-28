/*
 * A152560  a(n) = A131205(A005578(n)).
 * https://oeis.org/A152560
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A131205(A005578(n)), where A005578(n) =
 *            (2^(n+1)+3+(-1)^n)/6, A131205(1) = 1, A131205(k) = A131205(k-1)
 *            + A131205(floor(k/2)) + A131205(ceil(k/2))
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 9, u64 n <= 13, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A152560_get(uint64_t m)
{
    static seq_t *cache = NULL;
    static uint64_t len = 0;   /* indices 0..len-1 valid */
    static uint64_t cap = 0;
    if (cache == NULL) {
        cap = 1024;
        cache = mem_new(seq_t, (size_t)cap);
        cache[0] = (seq_t)0;
        cache[1] = (seq_t)1;
        len = 2;
    }
    if (m >= len) {
        if (m + 1 > cap) {
            uint64_t nc = cap;
            while (nc < m + 1) nc <<= 1;
            cache = mem_resize(seq_t, cache, (size_t)nc);
            cap = nc;
        }
        for (uint64_t i = len; i <= m; i++) {
            cache[i] = cache[i - 1] + cache[i >> 1] + cache[(i + 1) >> 1];
        }
        len = m + 1;
    }
    return cache[m];
}

seq_t a(idx_t n)
{
    if (n > 61) return (seq_t)0; /* index far beyond any feasible computation */
    uint64_t p = (uint64_t)1 << (n + 1);
    uint64_t m = (p + 3 + ((n & 1) ? 0 : 2)) / 6;
    /* (-1)^n: n even -> +1 => p+3+1 = p+4; n odd -> p+3-1 = p+2 */
    m = (p + ((n & 1) ? 2 : 4)) / 6;
    return A152560_get(m);
}
