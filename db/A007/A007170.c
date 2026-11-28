/*
 * A007170  Number of Q-graphs with 2n edges.
 * https://oeis.org/A007170
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007169(n) + (A294724(n) - A294728(n)) / 2
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/pow2.h"
#include "../utils/mem.h"

/* ---------------- A007169 ---------------- */

static int A007169_is_big(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 130; i++) x = x * 2;
    return !(x == 0);
}

static seq_t A007169_u128_to_seq(unsigned __int128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

typedef unsigned __int128 A007169_u128;

static uint64_t A007169_tot(uint64_t x)
{
    uint64_t r = x;
    for (uint64_t p = 2; p * p <= x; p++)
        if (x % p == 0) {
            while (x % p == 0) x /= p;
            r -= r / p;
        }
    if (x > 1) r -= r / x;
    return r;
}

static seq_t A007169_Hbig(idx_t p, idx_t q, idx_t r, int plus)
{
    seq_t t = 1;
    if (!plus) t = pow2(p);
    for (idx_t k = 0; k < r; k++) { t *= (idx_t)(q - k); t /= (idx_t)(k + 1); }
    seq_t s = 0;
    idx_t lim = p < r ? p : r;
    for (idx_t i = 0;; i++) {
        s += t;
        if (i == lim) break;
        t *= (idx_t)((p - i) * (r - i) * (plus ? 2 : 1));
        t /= (idx_t)((i + 1) * (q - r + i + 1) * (plus ? 1 : 2));
    }
    return s;
}

static A007169_u128 A007169_Hfix(idx_t p, idx_t q, idx_t r, int plus)
{
    A007169_u128 cq = 1, cp = 1, s = 0;
    for (idx_t k = 0; k < r; k++) cq = cq * (A007169_u128)(q - k) / (A007169_u128)(k + 1);
    idx_t lim = p < r ? p : r;
    for (idx_t i = 0;; i++) {
        idx_t e = plus ? i : p - i;
        A007169_u128 pw = e < 128 ? ((A007169_u128)1 << e) : (A007169_u128)0;
        s += cp * pw * cq;
        if (i == lim) break;
        cp = cp * (A007169_u128)(p - i) / (A007169_u128)(i + 1);
        cq = cq * (A007169_u128)(r - i) / (A007169_u128)(q - r + i + 1);
    }
    return s;
}

static seq_t A007169_a(idx_t n)
{
    if (n < 2) return 0;
    if (A007169_is_big()) {
        seq_t N = 0;
        for (idx_t d = 1; d <= n; d++) {
            if (n % d) continue;
            idx_t m = n / d;
            if (d & 1) N += A007169_Hbig(m - 1, 2 * m - 1, m - 1, 1) * (idx_t)A007169_tot(d);
            N += A007169_Hbig((m - 1) / 2, m - 1, m - 1, 0) * (idx_t)A007169_tot(2 * d);
        }
        N -= A007169_Hbig(n - 2, 2 * n, n - 1, 1);
        if (n & 1) N -= A007169_Hbig((n - 1) / 2 - 1, n, n - 1, 0);
        return N / (idx_t)(2 * n);
    } else {
        A007169_u128 N = 0;
        for (idx_t d = 1; d <= n; d++) {
            if (n % d) continue;
            idx_t m = n / d;
            if (d & 1) N += A007169_Hfix(m - 1, 2 * m - 1, m - 1, 1) * (A007169_u128)A007169_tot(d);
            N += A007169_Hfix((m - 1) / 2, m - 1, m - 1, 0) * (A007169_u128)A007169_tot(2 * d);
        }
        N -= A007169_Hfix(n - 2, 2 * n, n - 1, 1);
        if (n & 1) N -= A007169_Hfix((n - 1) / 2 - 1, n, n - 1, 0);
        A007169_u128 o = (A007169_u128)(2 * n);
        while (!(o & 1)) { o >>= 1; N >>= 1; }
        A007169_u128 x = o;
        for (int k = 0; k < 7; k++) x *= (A007169_u128)2 - o * x;
        N *= x;
        return A007169_u128_to_seq(N);
    }
}

/* ---------------- A294724 ---------------- */

static seq_t *A294724_res = NULL;
static idx_t A294724_done = 0;

static void A294724_build(idx_t n) {
    idx_t N = n + 1;
    idx_t m, i, j;
    seq_t *B = mem_new(seq_t, (size_t)(N + 2));
    seq_t *Q = mem_new(seq_t, (size_t)(N + 2));
    seq_t *R = mem_new(seq_t, (size_t)(N + 2));
    seq_t *P = mem_new(seq_t, (size_t)(N + 2));
    seq_t *S2 = mem_new(seq_t, (size_t)(N + 2));
    seq_t *D = mem_new(seq_t, (size_t)(N + 2));
    seq_t *E = mem_new(seq_t, (size_t)(N + 2));
    seq_t *res = mem_new(seq_t, (size_t)(N + 2));

    B[0] = 1; Q[0] = 1; R[0] = 1;
    for (m = 1; m <= N; m++) {
        B[m] = R[m - 1] * 2 - Q[m - 1];
        {
            seq_t q = 0;
            for (i = 0; i <= m; i++) q += B[i] * B[m - i];
            Q[m] = q;
        }
        {
            seq_t r = 0;
            for (i = 0; i <= m; i++) r += Q[i] * B[m - i];
            R[m] = r;
        }
    }
    P[0] = 0; S2[0] = 0;
    for (m = 1; m <= N; m++) {
        seq_t s2 = 0, s3 = 0;
        for (i = 1; i < m; i++) s2 += P[i] * P[m - i];
        S2[m] = s2;
        for (i = 1; i + 2 <= m; i++) s3 += P[i] * S2[m - i];
        P[m] = (seq_t)(m == 1 ? 1 : 0) + P[m - 1] + s2 * 2 - s3;
    }
    D[0] = 0;
    if (N >= 1) D[1] = 0;
    for (m = 2; m <= N; m++) D[m] = B[m - 1];
    for (m = 0; m <= N; m++) {
        seq_t e = 0;
        for (j = 0; j <= m; j++) e += D[j] * D[m - j];
        E[m] = e;
    }
    res[0] = 0;
    for (m = 1; m <= n; m++) {
        seq_t s = 0;
        idx_t t = m + 1;
        for (i = 1; i <= t; i++) s += P[i] * E[t - i];
        res[m] = s;
    }
    if (A294724_res) mem_free(A294724_res);
    A294724_res = res;
    A294724_done = n;
    mem_free(B); mem_free(Q); mem_free(R); mem_free(P);
    mem_free(S2); mem_free(D); mem_free(E);
}

static seq_t A294724_a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (n > A294724_done) {
        idx_t target = n;
        if (target < 2 * A294724_done && A294724_done < 5000) target = 2 * A294724_done;
        if (target < 64) target = 64;
        A294724_build(target);
    }
    return A294724_res[n];
}

/* ---------------- A294728 ---------------- */

static void a294728_blobs(idx_t N, seq_t *out) {
    seq_t *A = mem_new(seq_t, (size_t)(N + 1));
    seq_t *Q = mem_new(seq_t, (size_t)(N + 1));
    seq_t *R = mem_new(seq_t, (size_t)(N + 1));
    A[0] = 1; Q[0] = 1; R[0] = 1;
    out[0] = 1;
    for (idx_t m = 1; m <= N; m++) {
        A[m] = R[m - 1] * 2 - Q[m - 1];
        out[m] = A[m];
        if (m == N) break;
        seq_t q = 0;
        for (idx_t i = 0; i <= m; i++) q += A[i] * A[m - i];
        Q[m] = q;
        seq_t r = 0;
        for (idx_t i = 0; i <= m; i++) r += Q[i] * A[m - i];
        R[m] = r;
    }
    mem_free(A); mem_free(Q); mem_free(R);
}

static seq_t A294728_a(idx_t n) {
    if (n < 4) return 0;
    idx_t m = n - 4;
    seq_t *c = mem_new(seq_t, (size_t)(m + 1));
    c[0] = 1;
    for (idx_t t = 1; t <= m; t++) {
        idx_t s = t - 1;
        if (t & 1) {
            seq_t pos = 0, neg = 0;
            for (idx_t i = 0; i <= s; i++) {
                seq_t p = c[i] * c[s - i];
                if (i & 1) neg += p; else pos += p;
            }
            c[t] = pos - neg;
        } else {
            seq_t v = c[t - 1];
            for (idx_t i = 1; i <= s; i += 2) v += c[i] * c[s - i];
            c[t] = v;
        }
    }
    idx_t K = m / 2;
    seq_t *B = mem_new(seq_t, (size_t)(K + 2));
    a294728_blobs(K + 1, B);
    seq_t res = 0;
    for (idx_t k = 0; k <= K; k++) {
        seq_t d = (k == 0) ? (seq_t)1 : B[k + 1];
        res += c[m - 2 * k] * d;
    }
    mem_free(c); mem_free(B);
    return res;
}

/* ---------------- A007170 ---------------- */

seq_t a(idx_t n)
{
    seq_t x = A294724_a(n);
    seq_t y = A294728_a(n);
    return A007169_a(n) + (x - y) / 2;
}
