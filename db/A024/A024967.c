/*
 * A024967  Positions of primes in A003072.
 * https://oeis.org/A024967
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A003072(k) is the n-th prime; computed by
 *            sieving sums of 3 positive cubes and a prime sieve, doubling the
 *            limit as needed
 * Range:     u8 n <= 49, u16 n <= 5501, u32 n <= 8446, u64 n <= 8446,
 *            u128 n <= 8446, big any n
 * Validated: full, pass, 8446 terms through n = 8446 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *A024967_pos = NULL;
static size_t A024967_cnt = 0;
static uint64_t A024967_lim = 0;

static void A024967_build(uint64_t lim) {
    unsigned char *mark = (unsigned char *)calloc((size_t)lim + 1, 1);
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    uint64_t x, y, z, i, j, k = 0, c = 0;
    for (x = 1; 3 * x * x * x <= lim; x++) {
        uint64_t x3 = x * x * x;
        for (y = x; x3 + 2 * y * y * y <= lim; y++) {
            uint64_t s2 = x3 + y * y * y;
            for (z = y; ; z++) {
                uint64_t s = s2 + z * z * z;
                if (s > lim) break;
                mark[s] = 1;
            }
        }
    }
    for (i = 2; i * i <= lim; i++)
        if (!comp[i])
            for (j = i * i; j <= lim; j += i) comp[j] = 1;
    for (i = 0; i <= lim; i++) if (mark[i]) { k++; if (i >= 2 && !comp[i]) c++; }
    free(A024967_pos);
    A024967_pos = (uint64_t *)malloc((size_t)(c ? c : 1) * sizeof(uint64_t));
    A024967_cnt = 0;
    k = 0;
    for (i = 0; i <= lim; i++)
        if (mark[i]) {
            k++;
            if (i >= 2 && !comp[i]) A024967_pos[A024967_cnt++] = k;
        }
    free(mark);
    free(comp);
    A024967_lim = lim;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while (A024967_cnt < n) {
        uint64_t lim = A024967_lim ? A024967_lim * 2 : 65536;
        A024967_build(lim);
    }
    return (seq_t)A024967_pos[n - 1];
}
