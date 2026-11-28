/*
 * A353349  Sum of A353350 and its Dirichlet inverse.
 * https://oeis.org/A353349
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A353348(n) + A353350(n), where A353348 is the Dirichlet
 *            inverse of A353350: b(1)=1, b(n) = -Sum_{d|n, d>1}
 *            A353350(d)*b(n/d); a(1)=2
 * Range:     i8 n <= 65537, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, mem, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"
#include "../utils/mem.h"

static int A353350_f(uint64_t n)
{
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    uint64_t sum = 0;
    size_t i;

    if (n <= 1) return 1;
    factor_u64(n, primes, exps, &cnt);
    for (i = 0; i < cnt; ++i) {
        uint64_t pi = prime_pi_u64(primes[i]);
        uint64_t w = ((pi - 1) & 1) ? 2 : 1;
        sum += (exps[i] % 3) * w;
    }
    return (sum % 3) == 0;
}

static size_t A353349_find(const uint64_t *D, size_t cnt, uint64_t v)
{
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (D[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    size_t cap = 64, cnt = 0, i, j;
    uint64_t *D = (uint64_t *)malloc(cap * sizeof(uint64_t));
    int *f;
    seq_t *b;
    seq_t result;
    uint64_t d;

    for (d = 1; d * d <= N; d++) {
        if (N % d == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                D = (uint64_t *)realloc(D, cap * sizeof(uint64_t));
            }
            D[cnt++] = d;
            if (d != N / d) D[cnt++] = N / d;
        }
    }
    /* insertion sort */
    for (i = 1; i < cnt; i++) {
        uint64_t v = D[i];
        j = i;
        while (j > 0 && D[j - 1] > v) { D[j] = D[j - 1]; j--; }
        D[j] = v;
    }
    f = (int *)malloc(cnt * sizeof(int));
    b = mem_new(seq_t, cnt);
    for (i = 0; i < cnt; i++) f[i] = A353350_f(D[i]);

    b[0] = 1;
    for (i = 1; i < cnt; i++) {
        seq_t s = 0;
        uint64_t m = D[i];
        for (j = 1; j <= i; j++) {
            if (f[j] && m % D[j] == 0) {
                size_t k = A353349_find(D, cnt, m / D[j]);
                s += b[k];
            }
        }
        b[i] = -s;
    }
    result = b[cnt - 1] + (seq_t)f[cnt - 1];
    mem_free(b);
    free(f);
    free(D);
    return result;
}
