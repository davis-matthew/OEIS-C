/*
 * A258867  Positions n where A185653(n) = 0.
 * https://oeis.org/A258867
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (n-th index m >= 1) with A185653(m) = 0, where
 *            sum_m A185653(m) q^m = theta4(q)^3 * sum_{k>=0} (-1)^k (2k+1)
 *            q^(k(k+1)/2), theta4 = sum_{j in Z} (-1)^j q^(j^2); computed by
 *            sparse convolutions
 * Range:     u8 n <= 107, u16 n <= 2580, u32 n <= 2580, u64 n <= 2580,
 *            u128 n <= 2580, big any n
 * Validated: full, pass, 2580 terms through n = 2580 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *z_list = NULL;
static size_t z_cnt = 0;
static size_t z_limit = 0;

static void z_build(size_t N)
{
    long long *s = (long long *)calloc(N + 1, sizeof(long long));
    long long *t2 = (long long *)calloc(N + 1, sizeof(long long));
    long long *t3 = (long long *)calloc(N + 1, sizeof(long long));
    size_t i, j, k;
    if (!s || !t2 || !t3) exit(1);
    s[0] = 1;
    for (j = 1; j * j <= N; ++j) s[j * j] = (j & 1) ? -2 : 2;
    /* t2 = s*s */
    for (i = 0; i * i <= N; ++i) {
        for (j = 0; i * i + j * j <= N; ++j) {
            t2[i * i + j * j] += s[i * i] * s[j * j];
        }
    }
    /* t3 = t2*s */
    for (j = 0; j * j <= N; ++j) {
        for (i = 0; i + j * j <= N; ++i) {
            t3[i + j * j] += t2[i] * s[j * j];
        }
    }
    free(z_list);
    z_list = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    if (!z_list) exit(1);
    z_cnt = 0;
    for (i = 1; i <= N; ++i) {
        long long c = 0;
        for (k = 0; k * (k + 1) / 2 <= i; ++k) {
            long long term = (long long)(2 * k + 1) * t3[i - k * (k + 1) / 2];
            if (k & 1) c -= term; else c += term;
        }
        if (c == 0) z_list[z_cnt++] = (uint64_t)i;
    }
    z_limit = N;
    free(s); free(t2); free(t3);
}

seq_t a(idx_t n)
{
    size_t N = z_limit ? z_limit : 4096;
    if (z_limit == 0) z_build(N);
    while (z_cnt < (size_t)n) {
        N *= 2;
        z_build(N);
    }
    return (seq_t)z_list[(size_t)n - 1];
}
