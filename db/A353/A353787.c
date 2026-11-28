/*
 * A353787  a(n) = 1 if A084110(n) is equal to n, otherwise 0.
 * https://oeis.org/A353787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if A084110(n) = n, else 0; A084110 computed by walking
 *            the sorted divisors: e=1; for each divisor d, e = e/d if d | e
 *            else e*d
 * Range:     u8 n <= 47, u16 n <= 1376, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

static int A353787_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return (a < b) ? -1 : (a > b) ? 1 : 0;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return (seq_t)0;
    size_t cap = 4096, cnt = 0;
    uint64_t *divs = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t d = 1; d <= N / d; d++) {
        if (N % d == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                divs = (uint64_t *)realloc(divs, cap * sizeof(uint64_t));
            }
            divs[cnt++] = d;
            if (d != N / d) divs[cnt++] = N / d;
        }
    }
    qsort(divs, cnt, sizeof(uint64_t), A353787_cmp);
    seq_t e = (seq_t)1;
    for (size_t i = 0; i < cnt; i++) {
        seq_t d = (seq_t)divs[i];
        if (e % d == 0) e /= d;
        else e *= d;
    }
    free(divs);
    return (e == (seq_t)n) ? (seq_t)1 : (seq_t)0;
}
