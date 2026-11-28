/*
 * A352085  a(n) is the quotient wt(m^2) / wt(m), where wt = binary weight =
 *          A000120 and m = A352084(n).
 * https://oeis.org/A352085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = wt(m^2)/wt(m) where m = A352084(n) is the n-th positive
 *            integer with wt(m) | wt(m^2); computed by incremental search
 *            with caching
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned int *q_cache = NULL;
static size_t q_len = 0;
static size_t q_cap = 0;
static uint64_t q_next = 1;

static unsigned int q_pop128(unsigned __int128 x)
{
    return (unsigned int)__builtin_popcountll((uint64_t)x)
         + (unsigned int)__builtin_popcountll((uint64_t)(x >> 64));
}

seq_t a(idx_t n)
{
    while (q_len < (size_t)n) {
        uint64_t m = q_next++;
        unsigned int w = (unsigned int)__builtin_popcountll(m);
        unsigned int ws = q_pop128((unsigned __int128)m * m);
        if (ws % w == 0) {
            if (q_len == q_cap) {
                q_cap = q_cap ? q_cap * 2 : 1024;
                q_cache = (unsigned int *)realloc(q_cache, q_cap * sizeof(unsigned int));
            }
            q_cache[q_len++] = ws / w;
        }
    }
    return (seq_t)q_cache[n - 1];
}
