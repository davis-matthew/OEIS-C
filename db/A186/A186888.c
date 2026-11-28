/*
 * A186888  Indices of odd Kendall-Mann numbers (A000140).
 * https://oeis.org/A186888
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th odd term of A000140, where A000140(k)
 *            is the coefficient of x^floor(k*(k-1)/4) in Product_{j=1..k}
 *            (1+x+...+x^(j-1)); computed mod 2 by sieve-like incremental
 *            polynomial update
 * Range:     u8 n <= 59, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

static idx_t *a186888_list = 0;
static idx_t a186888_count = 0;

static void a186888_build(idx_t N)
{
    idx_t M = N * (N - 1) / 4;
    idx_t i, k;
    unsigned char *c = (unsigned char *)malloc((size_t)(M + 1));
    idx_t *res = (idx_t *)malloc(sizeof(idx_t) * (size_t)(N + 1));
    idx_t cnt = 0;
    for (i = 0; i <= M; i++) c[i] = 0;
    c[0] = 1;
    res[cnt++] = 1; /* k = 1: A000140(1) = 1 is odd */
    for (k = 2; k <= N; k++) {
        idx_t deg = k * (k - 1) / 2;
        idx_t top = deg < M ? deg : M;
        idx_t mid = k * (k - 1) / 4;
        for (i = 1; i <= top; i++) c[i] ^= c[i - 1];
        for (i = top; i >= k; i--) c[i] ^= c[i - k];
        if (c[mid] & 1) res[cnt++] = k;
    }
    free(c);
    if (a186888_list) free(a186888_list);
    a186888_list = res;
    a186888_count = cnt;
}

seq_t a(idx_t n)
{
    if (n < 1) return 1;
    {
        idx_t N = a186888_count ? 0 : 64;
        while (a186888_count < n) {
            if (N == 0) N = 64;
            a186888_build(N);
            N *= 2;
            if (a186888_count >= n) break;
        }
    }
    return (seq_t)a186888_list[n - 1];
}
