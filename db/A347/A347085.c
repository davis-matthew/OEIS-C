/*
 * A347085  Sum of A129283 and its Dirichlet inverse.
 * https://oeis.org/A347085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A129283(n) + A347084(n), where A129283(n) = n + n'
 *            (arithmetic derivative) and A347084 is the Dirichlet inverse of
 *            A129283: A347084(1) = 1, A347084(n) = -Sum_{d|n, d<n} A347084(d)
 *            * A129283(n/d)
 * Range:     i8 n <= 45, i16 n <= 6143, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A347085_b(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t d = 0;
    idx_t tmp = n;
    for (idx_t p = 2; p <= tmp / p; p++) {
        if (tmp % p == 0) {
            int e = 0;
            while (tmp % p == 0) {
                tmp /= p;
                e++;
            }
            d += (seq_t)e * (N / (seq_t)p);
        }
    }
    if (tmp > 1) {
        d += N / (seq_t)tmp;
    }
    return N + d;
}

static size_t A347085_find(const idx_t *divs, size_t cnt, idx_t v)
{
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (divs[mid] < v) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;

    size_t cnt = 0;
    for (idx_t i = 1; i <= n / i; i++) {
        if (n % i == 0) cnt += (i == n / i) ? 1 : 2;
    }

    idx_t *divs = mem_new(idx_t, cnt);
    seq_t *bv = mem_new(seq_t, cnt);
    seq_t *av = mem_new(seq_t, cnt);

    size_t lo = 0, hi = 0;
    for (idx_t i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            divs[lo++] = i;
            if (i != n / i) divs[cnt - 1 - hi++] = n / i;
        }
    }

    for (size_t i = 0; i < cnt; i++) bv[i] = A347085_b(divs[i]);

    av[0] = (seq_t)1;
    for (size_t i = 1; i < cnt; i++) {
        seq_t s = 0;
        for (size_t j = 0; j < i; j++) {
            if (divs[i] % divs[j] == 0) {
                size_t k = A347085_find(divs, cnt, divs[i] / divs[j]);
                s += av[j] * bv[k];
            }
        }
        av[i] = -s;
    }

    seq_t result = bv[cnt - 1] + av[cnt - 1];
    mem_free(divs);
    mem_free(bv);
    mem_free(av);
    return result;
}
