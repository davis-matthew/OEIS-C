/*
 * A353335  Dirichlet inverse of A353420.
 * https://oeis.org/A353335
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1; a(n) = -Sum_{d|n, d<n} A353420(n/d) * a(d)
 * Range:     i8 n <= 44, i16 n <= 1700, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/mem.h"

static seq_t A353420_a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    while (m > 0 && (m & 1) == 0)
        m >>= 1;

    seq_t s = 1;
    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            seq_t q = (seq_t)next_prime(p);
            while (m % p == 0) {
                m /= p;
                s *= q;
            }
        }
    }
    if (m > 1)
        s *= (seq_t)next_prime(m);

    seq_t r = s % 6;
    seq_t res = (seq_t)2 * (s / 6) + 1;
    if (r == 5)
        res += 1;
    return res;
}

static size_t A353335_find(const uint64_t *d, size_t cnt, uint64_t v)
{
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (d[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    size_t cnt = 0;
    for (uint64_t i = 1; i * i <= N; i++)
        if (N % i == 0) cnt += (i * i == N) ? 1 : 2;

    uint64_t *d = mem_new(uint64_t, cnt);
    size_t k = 0;
    for (uint64_t i = 1; i * i <= N; i++)
        if (N % i == 0) {
            d[k++] = i;
            if (i * i != N) d[k++] = N / i;
        }
    /* insertion sort */
    for (size_t i = 1; i < cnt; i++) {
        uint64_t v = d[i];
        size_t j = i;
        while (j > 0 && d[j - 1] > v) { d[j] = d[j - 1]; j--; }
        d[j] = v;
    }

    seq_t *f = mem_new(seq_t, cnt);
    seq_t *r = mem_new(seq_t, cnt);
    for (size_t i = 0; i < cnt; i++)
        f[i] = A353420_a((idx_t)d[i]);

    for (size_t i = 0; i < cnt; i++) {
        if (d[i] == 1) { r[i] = 1; continue; }
        seq_t sum = 0;
        for (size_t j = 0; j < i; j++) {
            if (d[i] % d[j] == 0) {
                size_t q = A353335_find(d, cnt, d[i] / d[j]);
                sum += f[q] * r[j];
            }
        }
        r[i] = -sum;
    }
    seq_t res = r[cnt - 1];
    mem_free(d);
    mem_free(f);
    mem_free(r);
    return res;
}
