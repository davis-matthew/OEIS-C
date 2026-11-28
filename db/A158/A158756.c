/*
 * A158756  Removed primes according to algorithm of A156284.
 * https://oeis.org/A158756
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd prime p not in A156284, i.e. removed by the rule
 *            "for each m>=3, remove prime p in (2^(m-1),2^m) if 2^m-p is a
 *            prime not removed earlier"; computed by sieve
 * Range:     u8 n <= 15, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *rm_list = NULL;
static uint64_t rm_cnt = 0;
static int rm_M = 2;

static void rm_build(int M)
{
    uint64_t lim = (uint64_t)1 << M;
    char *isp = (char *)malloc(lim + 1);
    char *rem = (char *)calloc(lim + 1, 1);
    uint64_t i, j;
    for (i = 0; i <= lim; i++) isp[i] = 1;
    isp[0] = 0; isp[1] = 0;
    for (i = 2; i * i <= lim; i++)
        if (isp[i])
            for (j = i * i; j <= lim; j += i) isp[j] = 0;
    free(rm_list);
    rm_list = (uint64_t *)malloc((lim + 1) * sizeof(uint64_t) / 2 + 16);
    rm_cnt = 0;
    for (int m = 3; m <= M; m++) {
        uint64_t s = (uint64_t)1 << (m - 1), e = (uint64_t)1 << m;
        for (uint64_t p = s + 1; p < e; p++) {
            if (!isp[p]) continue;
            uint64_t q = e - p;
            if (isp[q] && !rem[q]) {
                rem[p] = 1;
                rm_list[rm_cnt++] = p;
            }
        }
    }
    free(isp);
    free(rem);
    rm_M = M;
}

seq_t a(idx_t n)
{
    if (rm_list == NULL) rm_build(8);
    while (rm_cnt < (uint64_t)n) rm_build(rm_M + 1);
    return (seq_t)rm_list[n - 1];
}
