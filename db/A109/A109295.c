/*
 * A109295  Location of the first occurrence of the base-2 representation of n
 *          as a substring of A108737.
 * https://oeis.org/A109295
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least k >= 1 such that the binary expansion of n starts
 *            at term k of A108737 (found by building A108737 and searching)
 * Range:     u8 n <= 140, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    static uint8_t *bits = NULL;
    static size_t bits_cap = 0, bits_size = 0;
    static uint64_t *pos = NULL;
    static size_t pos_cap = 0;
    static idx_t next_m = 0;

    if (bits == NULL) {
        bits_cap = 1024;
        bits = (uint8_t *)malloc(bits_cap);
    }

    while (next_m <= n) {
        idx_t m = next_m;
        int len;
        uint8_t u[64];
        if (m == 0) {
            len = 1;
            u[0] = 0;
        } else {
            idx_t tmp = m;
            len = 0;
            do { tmp >>= 1; len++; } while (tmp);
            for (int i = len - 1; i >= 0; --i) {
                u[i] = (uint8_t)(m & 1);
                m >>= 1;
            }
        }

        uint64_t where = 0;
        int found = 0;
        if ((size_t)len <= bits_size) {
            for (size_t i = 0; i <= bits_size - (size_t)len; ++i) {
                int ok = 1;
                for (int j = 0; j < len; ++j) {
                    if (bits[i + j] != u[j]) { ok = 0; break; }
                }
                if (ok) { found = 1; where = (uint64_t)i + 1; break; }
            }
        }

        if (!found) {
            size_t kmax = bits_size < (size_t)len ? bits_size : (size_t)len;
            int k;
            for (k = (int)kmax; k > 0; --k) {
                int ok = 1;
                for (int j = 0; j < k; ++j) {
                    if (bits[bits_size - k + j] != u[j]) { ok = 0; break; }
                }
                if (ok) break;
            }
            where = (uint64_t)(bits_size - (size_t)k) + 1;
            for (int j = k; j < len; ++j) {
                if (bits_size == bits_cap) {
                    bits_cap *= 2;
                    bits = (uint8_t *)realloc(bits, bits_cap);
                }
                bits[bits_size++] = u[j];
            }
        }

        if ((size_t)next_m >= pos_cap) {
            size_t nc = pos_cap ? pos_cap * 2 : 1024;
            pos = (uint64_t *)realloc(pos, nc * sizeof(uint64_t));
            pos_cap = nc;
        }
        pos[(size_t)next_m] = where;
        ++next_m;
    }

    return (seq_t)pos[(size_t)n];
}
