/*
 * A346248  Dirichlet inverse of -A252748, 2*n - A003961(n).
 * https://oeis.org/A346248
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(1) = 1; a(n) = -Sum_{d|n, d>1} b(d)*a(n/d), where b(d) = 2*d -
 *            A003961(d) (Dirichlet inverse of b = -A252748)
 * Range:     i8 n <= 31, i16 n <= 511, i32 n <= 34816, i64 n <= 34816,
 *            i128 n <= 34816, big any n
 * Validated: full, pass, 34816 terms through n = 34816 (2026-11-26)
 * Helpers:   mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/next_prime.h"
#include "../utils/mem.h"

static seq_t A003961_a(idx_t n) {
    seq_t result = 1;
    uint64_t m = n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)q;
            }
        }
    }
    if (m > 1) {
        result *= (seq_t)next_prime(m);
    }
    return result;
}

static size_t find_div(const uint64_t *ds, size_t cnt, uint64_t v) {
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (ds[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    uint64_t *ds = (uint64_t *)malloc(sizeof(uint64_t) * 200000);
    size_t cnt = 0;
    for (uint64_t d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            ds[cnt++] = d;
            if (d != n / d) ds[cnt++] = n / d;
        }
    }
    for (size_t i = 1; i < cnt; i++) {
        uint64_t v = ds[i];
        size_t j = i;
        while (j > 0 && ds[j - 1] > v) { ds[j] = ds[j - 1]; j--; }
        ds[j] = v;
    }
    seq_t *b = mem_new(seq_t, cnt);
    seq_t *r = mem_new(seq_t, cnt);
    for (size_t i = 0; i < cnt; i++) {
        b[i] = (seq_t)2 * (seq_t)ds[i] - A003961_a((idx_t)ds[i]);
    }
    for (size_t i = 0; i < cnt; i++) {
        if (i == 0) { r[0] = 1; continue; }
        seq_t s = 0;
        for (size_t j = 1; j <= i; j++) {
            if (ds[i] % ds[j] == 0) {
                size_t k = find_div(ds, cnt, ds[i] / ds[j]);
                s += b[j] * r[k];
            }
        }
        r[i] = -s;
    }
    seq_t res = r[cnt - 1];
    mem_free(b);
    mem_free(r);
    free(ds);
    return res;
}
