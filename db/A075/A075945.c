/*
 * A075945  Positions of check bits in code in A075943.
 * https://oeis.org/A075945
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search -- greedy parity-check construction of the binary
 *            lexicode with minimum distance 9: each new column is the
 *            smallest vector that is not the XOR of at most 7 earlier
 *            columns. A new power of 2 is a check bit. a(n) is the n-th
 *            column that is not a power of 2
 * Range:     u8 n <= 0, u16 n <= 5, u32 n <= 27, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    static unsigned char *dist = NULL; /* min #columns XORing to v, capped at 8 */
    static uint64_t size = 0;          /* 2^(number of check bits)            */
    static uint64_t ptr = 1;           /* smallest vector possibly uncovered   */
    static uint64_t *info = NULL;      /* non-check (information) columns      */
    static idx_t cnt = 0, cap = 0;

    if (dist == NULL) {
        size = 1;
        dist = (unsigned char *)malloc(1);
        dist[0] = 0;
        ptr = 1;
    }

    while (cnt <= n) {
        while (ptr < size && dist[ptr] < 8) ptr++;
        if (ptr < size) {
            uint64_t h = ptr, v;
            if (cnt == cap) {
                cap = cap ? cap * 2 : 16;
                info = (uint64_t *)realloc(info, (size_t)cap * sizeof(uint64_t));
            }
            info[cnt++] = h;
            for (v = 0; v < size; ++v) {
                uint64_t w = v ^ h;
                if (v < w) {
                    unsigned char x = dist[v], y = dist[w];
                    unsigned char x1 = (unsigned char)(y + 1 < x ? y + 1 : x);
                    unsigned char y1 = (unsigned char)(x + 1 < y ? x + 1 : y);
                    dist[v] = x1;
                    dist[w] = y1;
                }
            }
        } else {
            /* add a new check bit: column = size (a power of 2) */
            uint64_t v;
            dist = (unsigned char *)realloc(dist, (size_t)(size * 2));
            for (v = 0; v < size; ++v) {
                unsigned char d = (unsigned char)(dist[v] + 1);
                dist[v + size] = d > 8 ? 8 : d;
            }
            size *= 2;
        }
    }
    return (seq_t)info[n];
}
