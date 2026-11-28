/*
 * A125020  a(n) = (A124983(n)-1)/4.
 * https://oeis.org/A125020
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A124983(n)-1)/4, where A124983 lists 1 and the numbers m
 *            == 1 (mod 4) with exactly one representation as a sum of two
 *            squares, that representation being non-primitive. Computed by a
 *            search with trial-division factoring
 * Range:     u8 n <= 29, u16 n <= 2811, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool ok_cand(uint64_t m) {
    if (m == 1) return true;
    bool has3 = false;
    uint64_t prod = 1;
    for (uint64_t d = 3; d * d <= m; d += 2) {
        if (m % d == 0) {
            int e = 0;
            while (m % d == 0) { m /= d; e++; }
            if (d % 4 == 3) {
                if (e & 1) return false;
                has3 = true;
            } else {
                prod *= (uint64_t)(e + 1);
                if (prod > 2) return false;
            }
        }
    }
    if (m > 1) {
        if (m % 4 == 3) return false;
        prod *= 2;
        if (prod > 2) return false;
    }
    return has3 && prod <= 2;
}

static uint64_t *g_terms = 0;
static uint64_t g_cnt = 0, g_cap = 0, g_next = 1;

seq_t a(idx_t n) {
    while (g_cnt < (uint64_t)n) {
        uint64_t m = g_next;
        g_next += 4;
        if (ok_cand(m)) {
            if (g_cnt == g_cap) {
                g_cap = g_cap ? g_cap * 2 : 1024;
                g_terms = (uint64_t *)realloc(g_terms, g_cap * sizeof(uint64_t));
            }
            g_terms[g_cnt++] = (m - 1) / 4;
        }
    }
    return (seq_t)g_terms[(uint64_t)n - 1];
}
