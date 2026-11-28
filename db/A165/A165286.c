/*
 * A165286  Primes which are the sum of two or more consecutive terms of
 *          A072055.
 * https://oeis.org/A165286
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime (in increasing order) that equals a sum of
 *            3,5,7,... consecutive terms of A072055
 *            (A072055(i)=2*prime(i)+1); computed by sieve + enumeration of
 *            all consecutive sums up to a doubling limit
 * Range:     u8 n <= 7, u16 n <= 1574, u32 n <= 10000, u64 n <= 10000,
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

static uint64_t *A165286_res = NULL;
static size_t A165286_cnt = 0;

static void A165286_build(uint64_t X)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)X + 1, 1);
    unsigned char *mark = (unsigned char *)calloc((size_t)X + 1, 1);
    uint64_t *t = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)X / 2 + 2));
    size_t m = 0;
    uint64_t i, j;
    if (!comp || !mark || !t) abort();
    comp[0] = 1;
    if (X >= 1) comp[1] = 1;
    for (i = 2; i * i <= X; i++)
        if (!comp[i])
            for (j = i * i; j <= X; j += i) comp[j] = 1;
    for (i = 2; 2 * i + 1 <= X; i++)
        if (!comp[i]) t[m++] = 2 * i + 1;
    for (size_t s = 0; s + 1 < m; s++) {
        uint64_t sum = t[s];
        for (size_t e = s + 1; e < m; e++) {
            sum += t[e];
            if (sum > X) break;
            if (((e - s + 1) & 1) && !comp[sum]) mark[sum] = 1;
        }
    }
    size_t c = 0;
    for (i = 0; i <= X; i++) if (mark[i]) c++;
    free(A165286_res);
    A165286_res = (uint64_t *)malloc(sizeof(uint64_t) * (c + 1));
    if (!A165286_res) abort();
    c = 0;
    for (i = 0; i <= X; i++) if (mark[i]) A165286_res[c++] = i;
    A165286_cnt = c;
    free(comp); free(mark); free(t);
}

seq_t a(idx_t n)
{
    static uint64_t lim = 0;
    if (lim == 0) lim = 2048;
    while ((uint64_t)n > A165286_cnt || A165286_cnt == 0) {
        A165286_build(lim);
        if ((uint64_t)n <= A165286_cnt) break;
        lim *= 4;
    }
    return (seq_t)A165286_res[n - 1];
}
