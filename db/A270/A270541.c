/*
 * A270541  a(n) = A001359(n) - A001359(n+1) - A001359(n+2) + A001359(n+3).
 * https://oeis.org/A270541
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = t(n) - t(n+1) - t(n+2) + t(n+3), where t(k) = A001359(k)
 *            is the k-th lesser twin prime (computed by sieve of
 *            Eratosthenes)
 * Range:     i8 n <= 29, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *a270541_tw = NULL;
static size_t a270541_cnt = 0;
static uint64_t a270541_lim = 0;

static void a270541_extend(uint64_t newlim) {
    unsigned char *comp = (unsigned char *)malloc((size_t)(newlim + 3));
    uint64_t i, j, top = newlim + 2;
    size_t cap = 1024, c = 0;
    uint64_t *list;
    memset(comp, 0, (size_t)(newlim + 3));
    comp[0] = comp[1] = 1;
    for (i = 2; i <= top / i; i++)
        if (!comp[i])
            for (j = i * i; j <= top; j += i) comp[j] = 1;
    list = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (i = 2; i <= newlim; i++) {
        if (!comp[i] && !comp[i + 2]) {
            if (c == cap) {
                cap *= 2;
                list = (uint64_t *)realloc(list, cap * sizeof(uint64_t));
            }
            list[c++] = i;
        }
    }
    free(comp);
    free(a270541_tw);
    a270541_tw = list;
    a270541_cnt = c;
    a270541_lim = newlim;
}

static uint64_t a270541_t(uint64_t k) {
    while ((uint64_t)a270541_cnt < k) {
        uint64_t nl = a270541_lim ? a270541_lim * 2 : 4096;
        a270541_extend(nl);
    }
    return a270541_tw[k - 1];
}

seq_t a(idx_t n) {
    seq_t r = (seq_t)a270541_t((uint64_t)n);
    r -= (seq_t)a270541_t((uint64_t)n + 1);
    r -= (seq_t)a270541_t((uint64_t)n + 2);
    r += (seq_t)a270541_t((uint64_t)n + 3);
    return r;
}
