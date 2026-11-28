/*
 * A382752  Numbers k such that A000005(k) = A065295(k).
 * https://oeis.org/A382752
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over k >= 2 for numbers with A000005(k) = A065295(k),
 *            where A065295(k) = #{ 1 <= s < k : s^s == s (mod k) }. Speed-up:
 *            pick a prime P that divides k exactly once. s^s == s (mod P)
 *            holds iff P | s or ord_P(s) | s-1, so only those s are tried:
 *            multiples of P, and for each divisor e of P-1 th...
 * Range:     u8 n <= 20, u16 n <= 543, u32 n <= 1600, u64 n <= 1600,
 *            u128 n <= 1600, big any n
 * Validated: full, pass, 1600 terms through n = 1600 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A382752_pw(uint64_t b, uint64_t e, uint64_t mod)
{
    uint64_t r = 1 % mod;
    b %= mod;
    while (e) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod;
        e >>= 1;
    }
    return r;
}

static uint64_t A382752_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t A382752_inv(uint64_t a, uint64_t m)
{
    long long t = 0, nt = 1, r = (long long)m, nr = (long long)(a % m), q, tmp;
    while (nr != 0) {
        q = r / nr;
        tmp = t - q * nt; t = nt; nt = tmp;
        tmp = r - q * nr; r = nr; nr = tmp;
    }
    if (t < 0) t += (long long)m;
    return (uint64_t)t;
}

static int A382752_factor(uint64_t n, uint64_t *pr, unsigned *ex)
{
    int c = 0;
    uint64_t p;
    for (p = 2; p <= n / p; p++) {
        if (n % p == 0) {
            unsigned e = 0;
            while (n % p == 0) { n /= p; e++; }
            pr[c] = p; ex[c] = e; c++;
        }
    }
    if (n > 1) { pr[c] = n; ex[c] = 1; c++; }
    return c;
}

static int A382752_test(uint64_t k)
{
    uint64_t pk[20], qp[20];
    unsigned ek[20], eq[20];
    static uint64_t dv[4096], ph[4096];
    int nk, nq, i, j, nd;
    uint64_t d = 1, cnt = 0, P = 0, s, g;

    if (k < 2) return 0;
    nk = A382752_factor(k, pk, ek);
    for (i = 0; i < nk; i++) {
        d *= (uint64_t)(ek[i] + 1);
        if (ek[i] == 1 && pk[i] > P) P = pk[i];
    }

#define A382752_FULL(sv) do { if (A382752_pw((sv), (sv), k) == (sv)) { if (++cnt > d) return 0; } } while (0)

    if (P == 0) {
        for (s = 1; s < k; s++) A382752_FULL(s);
        return cnt == d;
    }

    /* class P | s */
    for (s = P; s < k; s += P) A382752_FULL(s);

    /* factor P-1, build divisors with phi */
    nq = (P > 2) ? A382752_factor(P - 1, qp, eq) : 0;
    nd = 1; dv[0] = 1; ph[0] = 1;
    for (i = 0; i < nq; i++) {
        int cur = nd;
        uint64_t pp = 1, phm = 1;
        unsigned a;
        for (a = 1; a <= eq[i]; a++) {
            pp *= qp[i];
            phm = (a == 1) ? (qp[i] - 1) : phm * qp[i];
            for (j = 0; j < cur; j++) {
                dv[nd] = dv[j] * pp;
                ph[nd] = ph[j] * phm;
                nd++;
            }
        }
    }
    for (i = 1; i < nd; i++) {
        uint64_t x = dv[i], y = ph[i];
        j = i - 1;
        while (j >= 0 && dv[j] > x) { dv[j + 1] = dv[j]; ph[j + 1] = ph[j]; j--; }
        dv[j + 1] = x; ph[j + 1] = y;
    }

    /* primitive root of P */
    if (P == 2) g = 1;
    else {
        for (g = 2;; g++) {
            int ok = 1;
            for (i = 0; i < nq; i++)
                if (A382752_pw(g, (P - 1) / qp[i], P) == 1) { ok = 0; break; }
            if (ok) break;
        }
    }

    {
        uint64_t m = k / P;
        for (i = 0; i < nd; i++) {
            uint64_t e = dv[i], phe = ph[i];
            uint64_t costA = e + phe * (m / e + 1) * 40;
            uint64_t costB = (k / e + 1) * (uint64_t)(nq + 2) * 20;
            if (costA <= costB) {
                uint64_t h = A382752_pw(g, (P - 1) / e, P);
                uint64_t r = 1 % P, inv = (e > 1) ? A382752_inv(P % e, e) : 0;
                uint64_t step = P * e, jj;
                for (jj = 1; jj <= e; jj++) {
                    uint64_t t, s0;
                    r = r * h % P;
                    if (A382752_gcd(jj, e) != 1) continue;
                    if (e > 1)
                        t = ((1 + e - r % e) % e) * inv % e;
                    else
                        t = 0;
                    s0 = r + P * t;
                    for (s = s0; s < k; s += step) A382752_FULL(s);
                }
            } else {
                for (s = (e == 1) ? 1 : 1 + e; s < k; s += e) {
                    uint64_t x = s % P;
                    int ok = 1, q;
                    if (x == 0) continue;
                    if (A382752_pw(x, e, P) != 1) continue;
                    for (q = 0; q < nq; q++) {
                        if (e % qp[q] == 0 && A382752_pw(x, e / qp[q], P) == 1) { ok = 0; break; }
                    }
                    if (ok) A382752_FULL(s);
                }
            }
        }
    }
#undef A382752_FULL
    return cnt == d;
}

static uint64_t *A382752_cache = 0;
static size_t A382752_cnt = 0, A382752_cap = 0;
static uint64_t A382752_next = 2;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A382752_cnt < (size_t)n) {
        if (A382752_test(A382752_next)) {
            if (A382752_cnt == A382752_cap) {
                A382752_cap = A382752_cap ? A382752_cap * 2 : 256;
                A382752_cache = (uint64_t *)realloc(A382752_cache, A382752_cap * sizeof(uint64_t));
            }
            A382752_cache[A382752_cnt++] = A382752_next;
        }
        A382752_next++;
    }
    return (seq_t)A382752_cache[n - 1];
}
