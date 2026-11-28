/*
 * A347316  Irregular triangle read by rows: T(n,k) = number of times k
 *          appears in n-th row of A342585, n >= 0.
 * https://oeis.org/A347316
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = number of times k appears in row n of A342585 (rows =
 *            inventory blocks, each ending at a 0), k = 0..max of row n.
 *            Computed by simulating A342585
 * Range:     u8 n <= 10295, u16 n <= 10295, u32 n <= 10295, u64 n <= 10295,
 *            u128 n <= 10295, big any n
 * Validated: full, pass, 10296 terms through n = 10295 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    static uint64_t *flat = NULL;
    static size_t flat_len = 0, flat_cap = 0;
    static uint64_t *freq = NULL;
    static size_t freq_cap = 0;

    if (!freq) {
        freq_cap = 64;
        freq = (uint64_t*)calloc(freq_cap, sizeof(uint64_t));
    }
    while ((idx_t)flat_len <= n) {
        size_t rcap = 16, rlen = 0, i = 0;
        uint64_t *row = (uint64_t*)malloc(rcap * sizeof(uint64_t));
        uint64_t mx = 0;
        for (;;) {
            if (i >= freq_cap) {
                size_t nc = freq_cap * 2;
                while (nc <= i) nc *= 2;
                freq = (uint64_t*)realloc(freq, nc * sizeof(uint64_t));
                memset(freq + freq_cap, 0, (nc - freq_cap) * sizeof(uint64_t));
                freq_cap = nc;
            }
            uint64_t c = freq[i];
            if (rlen == rcap) {
                rcap *= 2;
                row = (uint64_t*)realloc(row, rcap * sizeof(uint64_t));
            }
            row[rlen++] = c;
            if (c > mx) mx = c;
            if (c >= freq_cap) {
                size_t nc = freq_cap;
                while (nc <= (size_t)c) nc *= 2;
                freq = (uint64_t*)realloc(freq, nc * sizeof(uint64_t));
                memset(freq + freq_cap, 0, (nc - freq_cap) * sizeof(uint64_t));
                freq_cap = nc;
            }
            freq[c]++;
            if (c == 0) break;
            i++;
        }
        size_t w = (size_t)mx + 1;
        while (flat_len + w > flat_cap) {
            flat_cap = flat_cap ? flat_cap * 2 : 64;
            flat = (uint64_t*)realloc(flat, flat_cap * sizeof(uint64_t));
        }
        for (size_t k = 0; k < w; ++k) flat[flat_len + k] = 0;
        for (size_t k = 0; k < rlen; ++k) flat[flat_len + (size_t)row[k]]++;
        flat_len += w;
        free(row);
    }
    return (seq_t)flat[(size_t)n];
}
