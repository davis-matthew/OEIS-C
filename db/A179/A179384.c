/*
 * A179384  Nonprimes in A040976.
 * https://oeis.org/A179384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = p-2 for the n-th prime p such that p-2 is not prime (a(n)
 *            in A040976 but not in A001359); computed by a sieve of
 *            Eratosthenes
 * Range:     u8 n <= 38, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a179384_list = NULL;
static size_t a179384_cnt = 0;
static uint64_t a179384_lim = 0;

static void a179384_extend(uint64_t lim) {
    unsigned char *comp = (unsigned char *)malloc((size_t)(lim + 1));
    uint64_t i, j;
    size_t cap = 1024, c = 0;
    uint64_t *list;
    memset(comp, 0, (size_t)(lim + 1));
    comp[0] = comp[1] = 1;
    for (i = 2; i <= lim / i; i++)
        if (!comp[i])
            for (j = i * i; j <= lim; j += i) comp[j] = 1;
    list = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (i = 2; i <= lim; i++) {
        if (!comp[i] && (i < 4 || comp[i - 2])) {
            if (c == cap) {
                cap *= 2;
                list = (uint64_t *)realloc(list, cap * sizeof(uint64_t));
            }
            list[c++] = i - 2;
        }
    }
    free(comp);
    free(a179384_list);
    a179384_list = list;
    a179384_cnt = c;
    a179384_lim = lim;
}

seq_t a(idx_t n) {
    while ((uint64_t)a179384_cnt < (uint64_t)n) {
        uint64_t nl = a179384_lim ? a179384_lim * 2 : 4096;
        a179384_extend(nl);
    }
    return (seq_t)a179384_list[n - 1];
}
