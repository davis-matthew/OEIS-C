/*
 * A252460  Inverse permutation to A083221 considered as a permutation of
 *          natural numbers (with assumption that a(1) = 1).
 * https://oeis.org/A252460
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(1) = 1; for n>1: a(n) = 2 + (((x+y)^2 - x - 3*y)/2), x =
 *            A055396(n), y = A078898(n) (computed by an spf sieve)
 * Range:     u8 n <= 47, u16 n <= 725, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t N = (size_t)n;
    uint32_t *spf = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    if (!spf) return (seq_t)0;

    for (size_t i = 2; i <= N; ++i) {
        if (spf[i] == 0) {
            for (size_t j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }

    uint32_t p = spf[N];
    uint64_t x = 0, y = 0;
    for (size_t i = 2; i <= N; ++i) {
        if (spf[i] == (uint32_t)i && i <= p) ++x;
        if (spf[i] == p) ++y;
    }
    free(spf);

    seq_t X = (seq_t)x, Y = (seq_t)y;
    seq_t S = X + Y;
    return (seq_t)2 + (S * S - X - (seq_t)3 * Y) / 2;
}
