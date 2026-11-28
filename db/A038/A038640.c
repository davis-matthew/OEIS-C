/*
 * A038640  Numbers k such that k-th and (k+1)-st term of A038593 differ by 9.
 * https://oeis.org/A038640
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A038593(k+1) - A038593(k) = 9; computed by
 *            enumerating cube differences a^3-b^3 (complete below 3M^2+3M+1),
 *            keeping those with 1..3 representations, sorting, and scanning
 *            for consecutive gaps of 9
 * Range:     u8 n <= 8, u16 n <= 500, u32 n <= 500, u64 n <= 500,
 *            u128 n <= 500, big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int A038640_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q);
}

static uint64_t *A038640_ks = NULL;
static size_t A038640_cnt = 0;
static uint64_t A038640_M = 0;

static void A038640_build(uint64_t M)
{
    uint64_t T = 3 * M * M + 3 * M + 1; /* differences below T are complete */
    size_t cap = 1024, m = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t a = 2; a <= M; ++a) {
        uint64_t a3 = a * a * a;
        for (uint64_t b = a - 1; b >= 1; --b) {
            uint64_t v = a3 - b * b * b;
            if (v >= T) break;
            if (m == cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[m++] = v;
        }
    }
    qsort(d, m, sizeof(uint64_t), A038640_cmp);
    uint64_t *u = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    size_t un = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && d[j] == d[i]) ++j;
        if (j - i <= 3) u[un++] = d[i];
        i = j;
    }
    free(d);
    free(A038640_ks);
    A038640_ks = (uint64_t *)malloc((un + 1) * sizeof(uint64_t));
    A038640_cnt = 0;
    for (size_t k = 0; k + 1 < un; ++k) {
        if (u[k + 1] - u[k] == 9) A038640_ks[A038640_cnt++] = (uint64_t)k + 1;
    }
    free(u);
    A038640_M = M;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038640_M == 0) A038640_build(200);
    while ((uint64_t)A038640_cnt < (uint64_t)n) A038640_build(A038640_M * 2);
    return (seq_t)A038640_ks[n - 1];
}
