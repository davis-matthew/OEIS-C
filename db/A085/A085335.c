/*
 * A085335  Duplicate of A069137.
 * https://oeis.org/A085335
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th number not representable as a sum of at most 6
 *            nonnegative cubes (bitset sieve, doubling bound); duplicate of
 *            A069137
 * Range:     i8 n <= 21, i16 n <= 21, i32 n <= 21, i64 n <= 21, i128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static idx_t A069137_int_cube_root(idx_t x)
{
    idx_t lo = 0, hi = x;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        __int128 cube = (__int128)mid * mid * mid;
        if (cube <= (__int128)x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

static inline void A069137_shift_or(const uint64_t *in, uint64_t *out,
                                    size_t shift, size_t words)
{
    size_t wshift = shift >> 6;
    unsigned bits = (unsigned)(shift & 63);

    for (size_t i = 0; i < words; ++i) {
        uint64_t val = in[i];
        if (!val) continue;
        size_t j = i + wshift;
        if (j >= words) break;
        if (bits == 0) {
            out[j] |= val;
        } else {
            out[j] |= val << bits;
            if (j + 1 < words)
                out[j + 1] |= val >> (64 - bits);
        }
    }
}

static seq_t A069137_a(idx_t n)
{
    idx_t B = 200;
    while (1) {
        size_t words = ((size_t)B >> 6) + 1;

        uint64_t *prev = (uint64_t *)calloc(words, sizeof(uint64_t));
        uint64_t *curr = (uint64_t *)calloc(words, sizeof(uint64_t));
        prev[0] = 1ULL;

        idx_t max_c = A069137_int_cube_root(B);
        idx_t *cubes = (idx_t *)malloc(sizeof(idx_t) * (size_t)max_c);
        for (idx_t i = 1; i <= max_c; ++i)
            cubes[i - 1] = i * i * i;

        for (int k = 1; k <= 6; ++k) {
            memcpy(curr, prev, words * sizeof(uint64_t));
            for (idx_t ci = 0; ci < max_c; ++ci)
                A069137_shift_or(prev, curr, (size_t)cubes[ci], words);
            uint64_t *tmp = prev; prev = curr; curr = tmp;
        }

        idx_t missing = 0;
        for (idx_t i = 1; i <= B; ++i) {
            size_t w = (size_t)i >> 6;
            uint64_t mask = 1ULL << ((size_t)i & 63);
            if ((prev[w] & mask) == 0) {
                ++missing;
                if (missing == n) {
                    free(prev);
                    free(curr);
                    free(cubes);
                    return (seq_t)i;
                }
            }
        }

        free(prev);
        free(curr);
        free(cubes);
        B <<= 1;
    }
}

seq_t a(idx_t n)
{
    return A069137_a(n);
}
