/*
 * A328536  G.f. = Phi*F^5, where Phi = g.f. for A028930, F = g.f. for
 *          A028959.
 * https://oeis.org/A328536
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = Phi*F^5, Phi = sum_{x,y} q^(2x^2+xy+3y^2) (A028930), F =
 *            sum_{x,y} q^(x^2+xy+6y^2) (A028959); a(n) = [q^n] Phi*F^5,
 *            computed by theta-series enumeration and truncated polynomial
 *            multiplication
 * Range:     u8 n <= 4, u16 n <= 17, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static void A328536_theta(seq_t *t, long long n, int which)
{
    long long L = 0;
    while (L * L <= n + 4) L++;
    L += 1;
    for (long long x = -L; x <= L; ++x) {
        for (long long y = -L; y <= L; ++y) {
            long long v;
            if (which == 0) v = 2 * x * x + x * y + 3 * y * y;
            else v = x * x + x * y + 6 * y * y;
            if (v <= n) t[v] += 1;
        }
    }
}

static void A328536_mul(seq_t *r, const seq_t *p, const seq_t *q, long long n)
{
    /* r = p*q truncated to degree n; r must not alias p or q */
    for (long long i = 0; i <= n; ++i) {
        seq_t s = 0;
        for (long long j = 0; j <= i; ++j)
            s += p[j] * q[i - j];
        r[i] = s;
    }
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    seq_t *phi = mem_new(seq_t, (size_t)N + 1);
    seq_t *f = mem_new(seq_t, (size_t)N + 1);
    seq_t *cur = mem_new(seq_t, (size_t)N + 1);
    seq_t *tmp = mem_new(seq_t, (size_t)N + 1);
    seq_t res;

    A328536_theta(phi, N, 0);
    A328536_theta(f, N, 1);

    for (long long i = 0; i <= N; ++i) cur[i] = phi[i];
    for (int k = 0; k < 5; ++k) {
        A328536_mul(tmp, cur, f, N);
        seq_t *s = cur; cur = tmp; tmp = s;
    }
    res = cur[N];

    mem_free(phi);
    mem_free(f);
    mem_free(cur);
    mem_free(tmp);
    return res;
}
