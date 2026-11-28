/*
 * A261817  Hankel determinants of order n for the sequence A189718.
 * https://oeis.org/A261817
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = det(s(i+j))_{0<=i,j<n} with s = A189718 (s(m) = parity of
 *            the number of nonzero base-3 digits of m). Computed modulo
 *            several primes in O(n^2) via the continued fraction of f = Sum
 *            s(i) x^(-i-1) (Euclid on x^(2n) and Sum_{i<2n} s(i) x^(2n-1-i)):
 *            with partial-quotient degrees d_k, n_k = d_1+...
 * Range:     i8 n <= 11, i16 n <= 20, i32 n <= 26, i64 n <= 48, i128 n <= 75,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

typedef unsigned __int128 A261817_u128;

static uint64_t *A261817_PR = NULL;
static size_t A261817_PRn = 0, A261817_PRcap = 0;

static uint64_t A261817_prime(size_t i) {
    while (A261817_PRn <= i) {
        uint64_t c = A261817_PRn ? A261817_PR[A261817_PRn - 1] - 2 : ((1ULL << 62) - 1);
        while (!is_prime_u64(c)) c -= 2;
        if (A261817_PRn == A261817_PRcap) {
            size_t nc = A261817_PRcap ? 2 * A261817_PRcap : 64;
            A261817_PR = (uint64_t *)realloc(A261817_PR, nc * sizeof(uint64_t));
            A261817_PRcap = nc;
        }
        A261817_PR[A261817_PRn++] = c;
    }
    return A261817_PR[i];
}

static uint64_t A261817_mm(uint64_t a, uint64_t b, uint64_t p) {
    return (uint64_t)(((A261817_u128)a * b) % p);
}

static uint64_t A261817_pw(uint64_t b, uint64_t e, uint64_t p) {
    uint64_t r = 1 % p;
    b %= p;
    while (e) {
        if (e & 1) r = A261817_mm(r, b, p);
        b = A261817_mm(b, b, p);
        e >>= 1;
    }
    return r;
}

static inline uint64_t A261817_shoup(uint64_t x, uint64_t w, uint64_t ws, uint64_t p) {
    uint64_t q = (uint64_t)(((A261817_u128)x * ws) >> 64);
    uint64_t r = x * w - q * p;
    return r >= p ? r - p : r;
}

static int A261817_s(idx_t n) {
    int res = 0;
    while (n > 0) {
        if (n % 3) res ^= 1;
        n /= 3;
    }
    return res;
}

/* Hankel determinant of order N of s, modulo p, via the Euclidean algorithm */
static uint64_t A261817_hank(const unsigned char *s, size_t N, uint64_t p, uint64_t *A, uint64_t *B) {
    size_t L = 2 * N, i;
    long long k;
    for (i = 0; i <= L; i++) A[i] = 0;
    A[L] = 1;
    for (i = 0; i < L; i++) B[L - 1 - i] = s[i];
    B[L] = 0;
    long long Dq = -1;
    for (k = (long long)L - 1; k >= 0; k--) if (B[k]) { Dq = k; break; }
    uint64_t *P = A, *Q = B;
    long long Dp = (long long)L;
    uint64_t H = 1, pr2 = 1, invlp = 1;
    size_t ncur = 0, j = 0;
    for (;;) {
        if (Dq < 0) return 0;
        size_t d = (size_t)(Dp - Dq);
        uint64_t lq = Q[Dq];
        uint64_t invq = A261817_pw(lq, p - 2, p);
        uint64_t rho = A261817_mm(lq, invlp, p);
        size_t nn = ncur + d;
        if (nn > N) return 0;
        uint64_t c = A261817_mm(rho, pr2, p);
        if (j & 1) c = c ? p - c : 0;
        uint64_t t = A261817_pw(c, (uint64_t)d, p);
        if (((d * (d - 1)) / 2) & 1) t = t ? p - t : 0;
        H = A261817_mm(H, t, p);
        if (nn == N) return H;
        pr2 = A261817_mm(pr2, A261817_mm(rho, rho, p), p);
        ncur = nn;
        j++;
        /* P = P mod Q */
        for (k = Dp; k >= Dq; k--) {
            uint64_t q = P[k];
            if (q == 0) continue;
            q = A261817_mm(q, invq, p);
            uint64_t qs = (uint64_t)(((A261817_u128)q << 64) / p);
            uint64_t *dst = P + (k - Dq);
            long long ii;
            for (ii = 0; ii <= Dq; ii++) {
                uint64_t tt = A261817_shoup(Q[ii], q, qs, p);
                uint64_t x = dst[ii];
                dst[ii] = x >= tt ? x - tt : x + p - tt;
            }
        }
        long long nd = -1;
        for (k = Dq - 1; k >= 0; k--) if (P[k]) { nd = k; break; }
        uint64_t *tmp = P; P = Q; Q = tmp;
        Dp = Dq; Dq = nd;
        invlp = invq;
    }
}

/* Garner mixed-radix digits; balanced digits in (-p/2, p/2] or plain in [0, p) */
static void A261817_garner(const uint64_t *x, size_t K, bool balanced, int64_t *dig) {
    size_t i, j;
    for (i = 0; i < K; i++) {
        uint64_t p = A261817_PR[i];
        uint64_t sum = 0, pm = 1;
        for (j = 0; j < i; j++) {
            uint64_t dj;
            if (dig[j] < 0) {
                dj = ((uint64_t)(-dig[j])) % p;
                dj = dj ? p - dj : 0;
            } else {
                dj = ((uint64_t)dig[j]) % p;
            }
            sum = (sum + A261817_mm(dj, pm, p)) % p;
            pm = A261817_mm(pm, A261817_PR[j] % p, p);
        }
        uint64_t d = (x[i] % p + p - sum) % p;
        d = A261817_mm(d, A261817_pw(pm, p - 2, p), p);
        if (balanced && d > p / 2) dig[i] = -(int64_t)(p - d);
        else dig[i] = (int64_t)d;
    }
}

seq_t a(idx_t n) {
    size_t N = (size_t)n, i;
    if (N == 0) return 1;
    unsigned char *s = (unsigned char *)malloc(2 * N);
    for (i = 0; i < 2 * N; i++) s[i] = (unsigned char)A261817_s((idx_t)i);
    uint64_t *A = (uint64_t *)malloc((2 * N + 1) * sizeof(uint64_t));
    uint64_t *B = (uint64_t *)malloc((2 * N + 1) * sizeof(uint64_t));

    /* Hadamard: |det| <= N^(N/2) <= 2^(N*bl/2); each prime > 2^61 */
    size_t bl = 0;
    { size_t t = N; while (t) { bl++; t >>= 1; } }
    size_t bits = (N * bl + 1) / 2 + 2;
    size_t K = bits / 61 + 1;

    uint64_t *r = (uint64_t *)malloc(K * sizeof(uint64_t));
    int64_t *dig = (int64_t *)malloc(K * sizeof(int64_t));
    for (i = 0; i < K; i++) {
        uint64_t p = A261817_prime(i);
        r[i] = A261817_hank(s, N, p, A, B);
    }

    A261817_garner(r, K, true, dig);
    int sign = 0;
    for (i = K; i-- > 0;) {
        if (dig[i] != 0) { sign = dig[i] < 0 ? -1 : 1; break; }
    }
    seq_t v = 0;
    if (sign != 0) {
        if (sign < 0) {
            for (i = 0; i < K; i++) {
                uint64_t p = A261817_PR[i];
                r[i] = r[i] ? p - r[i] : 0;
            }
        }
        A261817_garner(r, K, false, dig);
        for (i = K; i-- > 0;) {
            v = v * (idx_t)A261817_PR[i];
            v += (idx_t)dig[i];
        }
        if (sign < 0) v = -v;
    }
    free(dig);
    free(r);
    free(B);
    free(A);
    free(s);
    return v;
}
