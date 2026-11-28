/*
 * A347099  a(1) = 2; and for n > 1, a(n) = A336853(n) + A347098(n).
 * https://oeis.org/A347099
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 2; for n > 1, a(n) = A336853(n) + A347098(n), where
 *            A336853(n) = A003961(n) - n and A347098(1) = 1, A347098(n) =
 *            -Sum_{d|n, d<n} A336853(n/d)*A347098(d)
 * Range:     i8 n <= 23, i16 n <= 1023, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A347099_isp(uint64_t v)
{
    if (v < 2) return false;
    if (v < 4) return true;
    if ((v & 1) == 0) return false;
    for (uint64_t d = 3; d * d <= v; d += 2)
        if (v % d == 0) return false;
    return true;
}

static uint64_t A347099_nextp(uint64_t p)
{
    p++;
    while (!A347099_isp(p)) p++;
    return p;
}

/* A336853(k) = A003961(k) - k */
static seq_t A347099_B(uint64_t k)
{
    seq_t r = 1;
    uint64_t m = k;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = A347099_nextp(p);
            while (m % p == 0) {
                m /= p;
                r *= (seq_t)q;
            }
        }
    }
    if (m > 1) r *= (seq_t)A347099_nextp(m);
    return r - (seq_t)k;
}

static int A347099_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static size_t A347099_find(const uint64_t *dv, size_t cnt, uint64_t v)
{
    size_t lo = 0, hi = cnt;
    while (lo + 1 < hi) {
        size_t mid = (lo + hi) / 2;
        if (dv[mid] <= v) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)2;
    size_t cap = 64, cnt = 0;
    uint64_t *dv = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t d = 1; d * d <= N; d++) {
        if (N % d == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                dv = (uint64_t *)realloc(dv, cap * sizeof(uint64_t));
            }
            dv[cnt++] = d;
            if (d != N / d) dv[cnt++] = N / d;
        }
    }
    qsort(dv, cnt, sizeof(uint64_t), A347099_cmp);
    seq_t *Bd = mem_new(seq_t, cnt);
    for (size_t i = 0; i < cnt; i++) Bd[i] = A347099_B(dv[i]);
    seq_t *val = mem_new(seq_t, cnt);
    val[0] = 1;
    for (size_t i = 1; i < cnt; i++) {
        seq_t s = 0;
        for (size_t j = 0; j < i; j++) {
            if (dv[i] % dv[j] == 0) {
                size_t k = A347099_find(dv, cnt, dv[i] / dv[j]);
                s += Bd[k] * val[j];
            }
        }
        val[i] = -s;
    }
    seq_t res = Bd[cnt - 1] + val[cnt - 1];
    mem_free(val);
    mem_free(Bd);
    free(dv);
    return res;
}
