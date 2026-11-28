/*
 * A024370  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = A023532, t = (composite numbers).
 * https://oeis.org/A024370
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..k} s(j)*t(n+1-j), k=floor((n+1)/2), s=A023532
 *            (0 if 8j+9 is a square, else 1), t(i)=i-th composite number
 * Range:     u8 n <= 23, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A024370_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 0xFFFFFFFFULL, r = 0;
    while (lo <= hi) {
        uint64_t mid = (lo + hi) >> 1;
        if (mid * mid <= x) { r = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return r;
}

static int A023532_a(uint64_t j)
{
    uint64_t v = 8 * j + 9;
    uint64_t s = A024370_isqrt(v);
    return (s * s == v) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t limit = 2 * N + 20;
    unsigned char *comp = (unsigned char *)calloc(limit + 1, 1);
    uint64_t *t = (uint64_t *)malloc((N + 2) * sizeof(uint64_t));
    uint64_t i, cnt = 0;
    for (i = 2; i * i <= limit; i++)
        if (!comp[i])
            for (uint64_t m = i * i; m <= limit; m += i) comp[m] = 1;
    for (i = 4; i <= limit && cnt < N; i++)
        if (comp[i]) t[++cnt] = i;
    uint64_t k = (N + 1) / 2;
    seq_t sum = 0;
    for (uint64_t j = 1; j <= k; j++)
        if (A023532_a(j))
            sum += (seq_t)t[N + 1 - j];
    free(comp);
    free(t);
    return sum;
}
