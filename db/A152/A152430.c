/*
 * A152430  Irregular triangle read by rows, giving actual sums arising in
 *          A166709.
 * https://oeis.org/A152430
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row n lists the sorted distinct sums of consecutive primes among
 *            the first n primes (row length A166709(n)); a(k) is the k-th
 *            entry of the flattened triangle. Computed with a bitset
 * Range:     u8 n <= 486, u16 n <= 10421, u32 n <= 10421, u64 n <= 10421,
 *            u128 n <= 10421, big any n
 * Validated: full, pass, 10421 terms through n = 10421 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *A152430_row(uint64_t n, size_t *words, uint64_t *cnt)
{
    uint64_t *pr = (uint64_t *)malloc((size_t)n * sizeof(uint64_t));
    uint64_t *cum = (uint64_t *)calloc((size_t)n + 1, sizeof(uint64_t));
    uint64_t c = 0, x = 2;
    while (c < n) {
        int ok = 1;
        for (uint64_t d = 2; d * d <= x; ++d)
            if (x % d == 0) { ok = 0; break; }
        if (ok) pr[c++] = x;
        ++x;
    }
    for (uint64_t i = 0; i < n; ++i) cum[i + 1] = cum[i] + pr[i];
    size_t w = (size_t)(cum[n] >> 6) + 1;
    uint64_t *bs = (uint64_t *)calloc(w, sizeof(uint64_t));
    for (uint64_t i = 0; i < n; ++i)
        for (uint64_t j = i; j < n; ++j) {
            uint64_t s = cum[j + 1] - cum[i];
            bs[s >> 6] |= ((uint64_t)1 << (s & 63));
        }
    uint64_t total = 0;
    for (size_t i = 0; i < w; ++i) total += (uint64_t)__builtin_popcountll(bs[i]);
    *cnt = total;
    *words = w;
    free(pr);
    free(cum);
    return bs;
}

seq_t a(idx_t k)
{
    if (k == 0) return (seq_t)0;
    uint64_t rem = (uint64_t)k;
    for (uint64_t n = 1;; ++n) {
        size_t w;
        uint64_t cnt;
        uint64_t *bs = A152430_row(n, &w, &cnt);
        if (rem <= cnt) {
            uint64_t seen = 0;
            for (size_t i = 0; i < w; ++i) {
                uint64_t word = bs[i];
                while (word) {
                    int b = __builtin_ctzll(word);
                    if (++seen == rem) {
                        free(bs);
                        return (seq_t)(((uint64_t)i << 6) + (uint64_t)b);
                    }
                    word &= word - 1;
                }
            }
            free(bs);
            return (seq_t)0;
        }
        rem -= cnt;
        free(bs);
    }
}
