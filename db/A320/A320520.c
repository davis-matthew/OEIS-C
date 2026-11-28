/*
 * A320520  Numbers k such that A320357(k+1)/A320357(k) = 3/2.
 * https://oeis.org/A320520
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A320357(k+1)/A320357(k) = 3/2, i.e.
 *            2*A320357(k+1-tau(k+1)) = A320357(k), where
 *            A320357(0)=A320357(1)=1,
 *            A320357(m)=A320357(m-1)+A320357(m-tau(m)); found by a
 *            sieve/search using residues mod 2^64, 2^61-1 and 2^32-5
 * Range:     u8 n <= 1, u16 n <= 6, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *B320520_res = NULL;
static size_t B320520_cnt = 0;
static uint64_t B320520_limit = 0;

static void B320520_build(uint64_t limit)
{
    const uint64_t M61 = (((uint64_t)1) << 61) - 1;
    const uint64_t P32 = 4294967291ULL;
    uint16_t *d = (uint16_t*)calloc((size_t)limit + 3, sizeof(uint16_t));
    uint64_t *x = (uint64_t*)malloc(((size_t)limit + 3) * sizeof(uint64_t));
    uint64_t *y = (uint64_t*)malloc(((size_t)limit + 3) * sizeof(uint64_t));
    uint32_t *z = (uint32_t*)malloc(((size_t)limit + 3) * sizeof(uint32_t));
    uint64_t *res = (uint64_t*)malloc(((size_t)limit + 3) * sizeof(uint64_t));
    size_t cnt = 0;
    if (!d || !x || !y || !z || !res) abort();
    for (uint64_t i = 1; i <= limit + 1; ++i)
        for (uint64_t j = i; j <= limit + 1; j += i) ++d[j];
    x[0] = 1; y[0] = 1; z[0] = 1;
    x[1] = 1; y[1] = 1; z[1] = 1;
    for (uint64_t m = 2; m <= limit + 1; ++m) {
        uint64_t p = m - d[m];
        x[m] = x[m - 1] + x[p];
        uint64_t t = y[m - 1] + y[p];
        if (t >= M61) t -= M61;
        y[m] = t;
        uint64_t u = (uint64_t)z[m - 1] + z[p];
        if (u >= P32) u -= P32;
        z[m] = (uint32_t)u;
    }
    for (uint64_t k = 1; k <= limit; ++k) {
        uint64_t p = k + 1 - d[k + 1];
        if (x[k] != 2 * x[p]) continue;
        uint64_t t = y[p] * 2;
        if (t >= M61) t -= M61;
        if (y[k] != t) continue;
        uint64_t u = (uint64_t)z[p] * 2;
        if (u >= P32) u -= P32;
        if ((uint64_t)z[k] != u) continue;
        res[cnt++] = k;
    }
    free(d); free(x); free(y); free(z);
    free(B320520_res);
    B320520_res = res;
    B320520_cnt = cnt;
    B320520_limit = limit;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (B320520_limit == 0) B320520_build(1u << 16);
    while (B320520_cnt < (size_t)n && B320520_limit < (((uint64_t)1) << 27))
        B320520_build(B320520_limit * 2);
    if (B320520_cnt < (size_t)n) return (seq_t)0;
    return (seq_t)B320520_res[n - 1];
}
