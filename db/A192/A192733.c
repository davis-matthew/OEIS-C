/*
 * A192733  Euler transform is sequence A004016.
 * https://oeis.org/A192733
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(q) = Prod_{k>0} (1 - q^k)^-a(k) = Sum_{n>=0} A004016(n) q^n;
 *            solved via inverse Euler transform: n*c(n) = Sum_{k=1..n} s(k)
 *            c(n-k), s(k) = Sum_{d|k} d*a(d), c = A004016, c(0)=1
 * Range:     i8 n <= 2, i16 n <= 5, i32 n <= 11, i64 n <= 22, i128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static long long A004016_chi3(uint64_t d)
{
    uint64_t r = d % 3;
    if (r == 1) return 1;
    if (r == 2) return -1;
    return 0;
}

static seq_t A004016_c(uint64_t n)
{
    if (n == 0) return (seq_t)1;
    long long s = 0;
    uint64_t d;
    for (d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            s += A004016_chi3(d);
            if (e != d) s += A004016_chi3(e);
        }
    }
    return (seq_t)s * 6;
}

static seq_t *g_a = 0;
static uint64_t g_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > g_cap) {
        uint64_t N = n < 64 ? 64 : (uint64_t)n;
        if (g_a) { mem_free(g_a); g_a = 0; }
        seq_t *c = mem_new(seq_t, N + 1);
        seq_t *s = mem_new(seq_t, N + 1);
        seq_t *acc = mem_new(seq_t, N + 1);
        seq_t *av = mem_new(seq_t, N + 1);
        uint64_t i, k, m;
        for (i = 0; i <= N; i++) c[i] = A004016_c(i);
        for (i = 1; i <= N; i++) {
            seq_t sv = (seq_t)i * c[i];
            for (k = 1; k < i; k++) sv -= s[k] * c[i - k];
            s[i] = sv;
            seq_t t = sv - acc[i];
            av[i] = t / (seq_t)i;
            t = av[i] * (seq_t)i;
            for (m = i; m <= N; m += i) acc[m] += t;
        }
        mem_free(c);
        mem_free(s);
        mem_free(acc);
        g_a = av;
        g_cap = N;
    }
    return g_a[n];
}
