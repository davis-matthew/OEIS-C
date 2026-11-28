/*
 * A035349  "DIK" (bracelet, indistinct, unlabeled) transform of A000237.
 * https://oeis.org/A035349
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = DIK(A000237)(n) = (1/2)*( (1/n)*Sum_{d|n} phi(d)*c(n/d) +
 *            R(n) ), a(0) = 1, * where A(x) = Sum_{k>=1} A000237(k) x^k, c(m)
 *            = [x^m] x*A'(x)/(1-A(x)) (cycle part), * R(n) = [x^n] (A(x) +
 *            A(x)^2/2 + A(x^2)/2 + A(x^2)... ) i.e. R(n) = Sum_m U(m)*T(n-m),
 *            * T(x) = 1/(1-A(x^2)), U(m) = A000237(m)...
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 34, u128 n <= 64,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   gcd_u64, mem, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"
#include "../utils/totient_u64.h"
#include "../utils/mem.h"

static seq_t h_mh_ch2(seq_t x)
{
    if (x % 2 == 0) return (x / 2) * (x - 1);
    return ((x - 1) / 2) * x;
}

#define H_MAXN 10010
#define H_FCAP 150

static seq_t h_A[H_MAXN + 3], h_S[H_MAXN + 3], h_W[H_MAXN + 3], h_Q[H_MAXN + 3], h_Bv[H_MAXN + 3], h_D[H_MAXN + 3];
static seq_t h_E[H_FCAP + 3], h_MCv[H_FCAP + 3];
static long long h_done_n = -1;
static int h_mode = -1;

static void h_mh_step(long long m)
{
    long long k, i, s;
    seq_t t = 0;
    for (k = 1; k <= m; k++) t += h_A[k] * h_S[m - k];
    h_S[m] = t;

    t = 0;
    for (i = 1; 2 * i < m; i++) t += h_A[i] * h_A[m - i];
    if (m % 2 == 0) t += h_mh_ch2(h_A[m / 2]);
    h_W[m] = t;

    t = 0;
    for (s = 2; s <= m; s++) t += h_W[s] * h_S[m - s];
    for (i = 1; 2 * i <= m; i++) t += h_A[i] * h_Q[m - 2 * i];
    h_Q[m] = t;

    t = 0;
    if (m % 2 == 0) t += h_S[m / 2];
    for (k = (m % 2 == 0) ? 2 : 1; k <= m; k += 2) t += h_A[k] * h_S[(m - k) / 2];
    h_Bv[m] = t + h_Q[m];
}

static void h_mh_init(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 300; i++) x = x + x;
    h_mode = (x == 0) ? 1 : 0;
    h_A[0] = 0;
    h_A[1] = 1;
    h_S[0] = 1;
    h_Q[0] = 0;
    h_W[0] = 0;
    h_W[1] = 0;
    h_done_n = 1;

    if (h_mode == 1) {
        long long m, deg, j, N = H_FCAP;
        for (deg = 0; deg <= N; deg++) h_E[deg] = 0;
        h_E[0] = 1;
        for (m = 1; m < N; m++) {
            seq_t b, r;
            long long jmax;
            h_mh_step(m);
            b = h_Bv[m];
            jmax = N / m;
            r = 1;
            for (j = 1; j <= jmax; j++) {
                seq_t xx = b + (seq_t)(j - 1);
                unsigned long long xr = (unsigned long long)(xx % (seq_t)j);
                unsigned long long g = gcd_u64((unsigned long long)j, xr);
                r = (r / (seq_t)((unsigned long long)j / g)) * (xx / (seq_t)g);
                h_MCv[j] = r;
            }
            for (deg = N; deg >= m; deg--) {
                seq_t acc = 0;
                for (j = 1; j * m <= deg; j++) acc += h_MCv[j] * h_E[deg - j * m];
                h_E[deg] += acc;
            }
            h_A[m + 1] = h_E[m];
        }
        h_done_n = N;
    }
}

static seq_t A000237_a(idx_t n)
{
    if (h_mode < 0) h_mh_init();
    if (n == 0) return 0;
    if (h_mode == 1) {
        if (n > (idx_t)H_FCAP) return 0;
        return h_A[n];
    }
    if (n > (idx_t)H_MAXN) return 0;
    while (h_done_n < (long long)n) {
        long long m = h_done_n, e, k;
        seq_t s = 0;
        h_mh_step(m);
        for (e = 1; e <= m; e++)
            if (m % e == 0) s += (seq_t)e * h_Bv[e];
        h_D[m] = s;
        s = 0;
        for (k = 1; k <= m; k++) s += h_D[k] * h_A[m - k + 1];
        h_A[m + 1] = s / (seq_t)m;
        h_done_n = m + 1;
    }
    return h_A[n];
}

#define H_P 2147483647ULL

static int h_w = -1;

static uint64_t h_modp(seq_t x)
{
    if (h_w <= 64) return (uint64_t)x % H_P;
    return (uint64_t)(x % (seq_t)H_P);
}

static uint64_t h_powp(uint64_t b, uint64_t e)
{
    uint64_t r = 1;
    b %= H_P;
    while (e) {
        if (e & 1) r = r * b % H_P;
        b = b * b % H_P;
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    long long N, m, k, d;
    seq_t *Av, *Sv, *cv, *T, *Num;
    seq_t sumc, R2, t, X, res;
    if (n == 0) return 1;
    if (h_mode < 0) h_mh_init();
    if (h_w < 0) {
        seq_t x = 1;
        int w = 0;
        while (x != 0 && w < 300) { x += x; w++; }
        h_w = w;
    }
    N = (long long)n;
    Av = mem_new(seq_t, N + 1);
    Sv = mem_new(seq_t, N + 1);
    cv = mem_new(seq_t, N + 1);
    T = mem_new(seq_t, N + 1);
    Num = mem_new(seq_t, N + 1);

    Av[0] = 0;
    for (k = 1; k <= N; k++) Av[k] = A000237_a((idx_t)k);

    Sv[0] = 1;
    for (m = 1; m <= N; m++) {
        t = 0;
        for (k = 1; k <= m; k++) t += Av[k] * Sv[m - k];
        Sv[m] = t;
    }
    cv[0] = 0;
    for (m = 1; m <= N; m++) {
        t = 0;
        for (k = 1; k <= m; k++) t += (seq_t)k * Av[k] * Sv[m - k];
        cv[m] = t;
    }
    sumc = 0;
    for (d = 1; d <= N; d++)
        if (N % d == 0) sumc += (seq_t)totient_u64((uint64_t)d) * cv[N / d];

    T[0] = 1;
    for (m = 1; m <= N; m++) {
        t = 0;
        for (k = 1; 2 * k <= m; k++) t += Av[k] * T[m - 2 * k];
        T[m] = t;
    }
    Num[0] = 0;
    for (m = 1; m <= N; m++) {
        t = 0;
        for (k = 1; 2 * k < m; k++) t += Av[k] * Av[m - k];
        if (m % 2 == 0) t += h_mh_ch2(Av[m / 2] + 1);
        Num[m] = Av[m] + t;
    }
    R2 = 0;
    for (m = 1; m <= N; m++) R2 += Num[m] * T[N - m];

    X = sumc + (seq_t)N * R2;

    if (h_mode == 0) {
        res = X / ((seq_t)2 * (seq_t)N);
    } else {
        /* modular pipeline mod p */
        uint64_t *Ap = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(N + 1));
        uint64_t *Sp = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(N + 1));
        uint64_t *Cp = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(N + 1));
        uint64_t *Tp = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(N + 1));
        uint64_t *Np = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(N + 1));
        uint64_t s, sc, r2, xp, rp, inv2 = (H_P + 1) / 2;
        long long twoN = 2 * N, o;
        int e = 0;
        seq_t r0, step, cand;
        long long cnt, kk;

        Ap[0] = 0;
        for (k = 1; k <= N; k++) Ap[k] = h_modp(Av[k]);
        Sp[0] = 1;
        for (m = 1; m <= N; m++) {
            s = 0;
            for (k = 1; k <= m; k++) s = (s + Ap[k] * Sp[m - k]) % H_P;
            Sp[m] = s;
        }
        Cp[0] = 0;
        for (m = 1; m <= N; m++) {
            s = 0;
            for (k = 1; k <= m; k++) s = (s + ((uint64_t)k * Ap[k] % H_P) * Sp[m - k]) % H_P;
            Cp[m] = s;
        }
        sc = 0;
        for (d = 1; d <= N; d++)
            if (N % d == 0) sc = (sc + (totient_u64((uint64_t)d) % H_P) * Cp[N / d]) % H_P;
        Tp[0] = 1;
        for (m = 1; m <= N; m++) {
            s = 0;
            for (k = 1; 2 * k <= m; k++) s = (s + Ap[k] * Tp[m - 2 * k]) % H_P;
            Tp[m] = s;
        }
        Np[0] = 0;
        for (m = 1; m <= N; m++) {
            s = 0;
            for (k = 1; 2 * k < m; k++) s = (s + Ap[k] * Ap[m - k]) % H_P;
            if (m % 2 == 0) {
                uint64_t x = Ap[m / 2];
                s = (s + ((x + 1) % H_P * x % H_P) * inv2) % H_P;
            }
            Np[m] = (Ap[m] + s) % H_P;
        }
        r2 = 0;
        for (m = 1; m <= N; m++) r2 = (r2 + Np[m] * Tp[N - m]) % H_P;
        xp = (sc + ((uint64_t)N % H_P) * r2) % H_P;
        rp = xp * h_powp((uint64_t)twoN % H_P, H_P - 2) % H_P;
        free(Ap); free(Sp); free(Cp); free(Tp); free(Np);

        o = twoN;
        while (o % 2 == 0) { o /= 2; e++; }

        if (e < h_w) {
            seq_t od = (seq_t)o, inv = (seq_t)o, Y, mask;
            int it;
            for (it = 0; it < 8; it++) inv = inv * ((seq_t)2 - od * inv);
            Y = X >> e;
            step = (seq_t)1 << (h_w - e);
            mask = step - 1;
            r0 = (Y * inv) & mask;
            cnt = 1LL << e;
        } else {
            r0 = 0;
            step = 1;
            cnt = 1LL << h_w;
        }
        res = r0;
        cand = r0;
        for (kk = 0; kk < cnt; kk++) {
            if (h_modp(cand) == rp) { res = cand; break; }
            cand += step;
        }
    }

    mem_free(Av);
    mem_free(Sv);
    mem_free(cv);
    mem_free(T);
    mem_free(Num);
    return res;
}
