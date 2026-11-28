/*
 * A139386  First gap of length at least n in A007950, lower end.
 * https://oeis.org/A139386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = lower end of the first gap of length >= n (gap = number
 *            of omitted integers) in A007950; computed by a bitset sieve over
 *            odd numbers, deleting stage-k victims directly via inverse
 *            position maps, with the search limit growing by 8x
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 21, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   ctz_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/ctz_u64.h"

static uint64_t A139386_find(unsigned n, uint64_t L) {
    uint64_t nbits = L / 2;               /* odd m = 2*i+1, i < nbits */
    size_t words = (size_t)(nbits / 64);
    uint64_t *bits = (uint64_t *)calloc(words, sizeof(uint64_t));
    uint64_t magic[64];
    int j, k;
    uint64_t result = 0;
    if (!bits) return 0;
    for (j = 2; j < 63; j++) {
        uint64_t d = (((uint64_t)1) << j) - 1;
        magic[j] = (UINT64_MAX / d) + 1;
    }
    for (k = 2; k < 40; k++) {
        uint64_t t;
        int first_out = 0;
        for (t = 1;; t++) {
            uint64_t p = t << k;
            for (j = k - 1; j >= 2; j--) {
                p += (uint64_t)((((unsigned __int128)(p - 1)) * magic[j]) >> 64);
            }
            if (p - 1 >= nbits) { first_out = (t == 1); break; }
            bits[(p - 1) >> 6] |= ((uint64_t)1) << ((p - 1) & 63);
        }
        if (first_out) break;
    }
    {
        uint64_t dmin = (n + 2) / 2;
        int64_t prev = -1;
        size_t w;
        for (w = 0; w < words; w++) {
            uint64_t x = ~bits[w];
            while (x) {
                int b = ctz_u64(x);
                int64_t idx = (int64_t)(w * 64 + (uint64_t)b);
                x &= x - 1;
                if (prev >= 0 && (uint64_t)(idx - prev) >= dmin) {
                    result = (uint64_t)prev * 2 + 1;
                    goto done;
                }
                prev = idx;
            }
        }
    }
done:
    free(bits);
    return result;
}

seq_t a(idx_t n) {
    static uint64_t cache[64];
    uint64_t r = 0;
    unsigned nn = (n > 60) ? 60 : (unsigned)n;
    int sh;
    if (n < 64 && cache[n]) return (seq_t)cache[n];
    for (sh = 10; sh <= 31; sh += 3) {
        r = A139386_find(nn, ((uint64_t)1) << sh);
        if (r) break;
    }
    if (!r) {
        r = A139386_find(nn, ((uint64_t)1) << 31);
    }
    if (n < 64) cache[n] = r;
    return (seq_t)r;
}
