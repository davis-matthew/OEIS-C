/*
 * A387362  Cyclic numbers k such that k+2 is also a cyclic number.
 * https://oeis.org/A387362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k such that gcd(k,phi(k)) = 1 and gcd(k+2,phi(k+2))
 *            = 1; computed by a doubling phi-sieve search
 * Range:     u8 n <= 52, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint32_t *a387362_list = NULL;
static size_t a387362_cnt = 0;
static uint64_t a387362_lim = 0;

static uint32_t a387362_gcd(uint32_t x, uint32_t y) {
    while (y) { uint32_t t = x % y; x = y; y = t; }
    return x;
}

static void a387362_extend(uint64_t newlim) {
    size_t sz = (size_t)newlim + 3;
    uint32_t *phi = (uint32_t *)malloc(sz * sizeof(uint32_t));
    unsigned char *cyc = (unsigned char *)malloc(sz);
    uint32_t *list;
    size_t cap = 1024, c = 0;
    uint64_t i, j, top = newlim + 2;
    for (i = 0; i <= top; i++) phi[i] = (uint32_t)i;
    for (i = 2; i <= top; i++) {
        if (phi[i] == (uint32_t)i) {
            for (j = i; j <= top; j += i) phi[j] -= phi[j] / (uint32_t)i;
        }
    }
    cyc[0] = 0;
    for (i = 1; i <= top; i++)
        cyc[i] = (a387362_gcd((uint32_t)i, phi[i]) == 1) ? 1 : 0;
    list = (uint32_t *)malloc(cap * sizeof(uint32_t));
    for (i = 1; i <= newlim; i++) {
        if (cyc[i] && cyc[i + 2]) {
            if (c == cap) {
                cap *= 2;
                list = (uint32_t *)realloc(list, cap * sizeof(uint32_t));
            }
            list[c++] = (uint32_t)i;
        }
    }
    free(phi);
    free(cyc);
    free(a387362_list);
    a387362_list = list;
    a387362_cnt = c;
    a387362_lim = newlim;
}

seq_t a(idx_t n) {
    while ((uint64_t)a387362_cnt < (uint64_t)n) {
        uint64_t nl = a387362_lim ? a387362_lim * 2 : 4096;
        a387362_extend(nl);
    }
    return (seq_t)a387362_list[n - 1];
}
