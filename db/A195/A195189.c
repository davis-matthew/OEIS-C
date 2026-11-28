/*
 * A195189  Denominators of a sequence leading to gamma = A001620.
 * https://oeis.org/A195189
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = (n+1) * A002207(n), where A002207(n) = denominator of the
 *            Gregory coefficient G_{n+1} = (1/(n+1)!) * Sum_{k=1..n+1}
 *            s(n+1,k)/(k+1) (s = signed Stirling numbers of the first kind).
 *            The denominator is D/gcd(X,D) with D = (n+1)! * lcm(1..n+2) and
 *            X = Sum s(n+1,k)*lcm/(k+1); exact for big inte...
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 18, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 441 terms through n = 440 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

static seq_t A195189_addm(seq_t a, seq_t b, seq_t m)
{
    if (a >= m - b) return a - (m - b);
    return a + b;
}

static seq_t A195189_mulm(seq_t a, seq_t b, seq_t m)
{
    seq_t r = 0;
    a %= m;
    b %= m;
    while (b != 0) {
        if ((b & 1) != 0) r = A195189_addm(r, a, m);
        a = A195189_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A195189_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1 % m;
    b %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A195189_mulm(r, b, m);
        b = A195189_mulm(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A195189_isprime(size_t x)
{
    if (x < 2) return false;
    for (size_t d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

/* exact path for arbitrary-precision seq_t */
static seq_t A195189_exact(idx_t n)
{
    size_t N = (size_t)n + 1;
    seq_t *c = mem_new(seq_t, N + 2);
    c[0] = 1;
    for (size_t i = 0; i < N; i++) {
        for (size_t k = i + 1; k >= 1; k--)
            c[k] = c[k - 1] + (seq_t)i * c[k];
        c[0] = (seq_t)i * c[0];
    }
    seq_t L = 1;
    for (size_t m = 2; m <= N + 1; m++) {
        seq_t mm = (seq_t)m;
        L = L / gcd(L, mm) * mm;
    }
    seq_t P = 0, M = 0;
    for (size_t k = 1; k <= N; k++) {
        seq_t t = c[k] * (L / (seq_t)(k + 1));
        if (((N - k) & 1) != 0) M += t; else P += t;
    }
    seq_t X = (P >= M) ? (P - M) : (M - P);
    seq_t fact = 1;
    for (size_t i = 2; i <= N; i++) fact *= (seq_t)i;
    seq_t D = fact * L;
    seq_t g = gcd(X, D);
    mem_free(c);
    return (seq_t)(n + 1) * (D / g);
}

/* native path: p-adic valuation of X for each prime p <= N+1 */
static seq_t A195189_native(idx_t n)
{
    size_t N = (size_t)n + 1;
    seq_t maxv = (seq_t)0 - 1;
    seq_t den = 1;
    seq_t *c = mem_new(seq_t, N + 2);
    for (size_t p = 2; p <= N + 1; p++) {
        if (!A195189_isprime(p)) continue;
        size_t e = 0, pw = 1;
        while (pw * p <= N + 1) { pw *= p; e++; }
        size_t vf = 0;
        for (size_t q = N / p; q > 0; q /= p) vf += q;
        size_t K = vf + e;
        seq_t sp = (seq_t)p;
        seq_t m = 1;
        for (size_t j = 0; j < K; j++) {
            if (m > maxv / sp) { mem_free(c); return 0; }
            m *= sp;
        }
        for (size_t k = 0; k <= N + 1; k++) c[k] = 0;
        c[0] = 1;
        for (size_t i = 0; i < N; i++) {
            seq_t si = (seq_t)i;
            for (size_t k = i + 1; k >= 1; k--)
                c[k] = A195189_addm(c[k - 1], A195189_mulm(si, c[k], m), m);
            c[0] = A195189_mulm(si, c[0], m);
        }
        seq_t phi = m / sp * (sp - 1);
        seq_t Y = 0;
        for (size_t k = 1; k <= N; k++) {
            size_t q = k + 1, v = 0;
            while (q % p == 0) { q /= p; v++; }
            seq_t pv = 1;
            for (size_t j = v; j < e; j++) pv *= sp;
            pv %= m;
            seq_t inv = A195189_powm((seq_t)q % m, phi - 1, m);
            seq_t t = A195189_mulm(A195189_mulm(c[k], pv, m), inv, m);
            if (((N - k) & 1) != 0)
                Y = A195189_addm(Y, (m - t) % m, m);
            else
                Y = A195189_addm(Y, t, m);
        }
        size_t vy = 0;
        if (Y == 0) vy = K;
        else {
            while (vy < K && Y % sp == 0) { Y /= sp; vy++; }
        }
        for (size_t j = vy; j < K; j++) den *= sp;
    }
    mem_free(c);
    return (seq_t)(n + 1) * den;
}

seq_t a(idx_t n)
{
    seq_t t = 1;
    for (int i = 0; i < 130; i++) t += t;
    if (t != 0) return A195189_exact(n);
    return A195189_native(n);
}
