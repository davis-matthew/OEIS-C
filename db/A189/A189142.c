/*
 * A189142  Positions of 0 in A189141; complement of A189143.
 * https://oeis.org/A189142
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189141, where A189141(1)=1;
 *            for k>1, A189141(k) = A189141(pi(k)) if k is prime, else 1 -
 *            A189141(k - pi(k)). Computed by sieve, doubling the limit until
 *            n zeros are found
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static size_t A189142_limit = 0;
static size_t A189142_cnt = 0;
static size_t *A189142_zeros = NULL;

static void A189142_build(size_t lim) {
    uint8_t *isp = (uint8_t *)malloc(lim + 1);
    uint8_t *s = (uint8_t *)malloc(lim + 1);
    size_t i, j, pc = 0;
    for (i = 0; i <= lim; ++i) isp[i] = 1;
    isp[0] = 0;
    if (lim >= 1) isp[1] = 0;
    for (i = 2; i * i <= lim; ++i)
        if (isp[i])
            for (j = i * i; j <= lim; j += i) isp[j] = 0;
    free(A189142_zeros);
    A189142_zeros = (size_t *)malloc((lim + 1) * sizeof(size_t));
    A189142_cnt = 0;
    s[0] = 0;
    s[1] = 1;
    for (i = 2; i <= lim; ++i) {
        if (isp[i]) {
            ++pc;
            s[i] = s[pc];
        } else {
            s[i] = (uint8_t)(1 - s[i - pc]);
        }
        if (s[i] == 0) A189142_zeros[A189142_cnt++] = i;
    }
    A189142_limit = lim;
    free(isp);
    free(s);
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t N = (size_t)n;
    if (A189142_limit == 0) A189142_build(1024);
    while (A189142_cnt < N) A189142_build(A189142_limit * 2);
    return (seq_t)A189142_zeros[N - 1];
}
