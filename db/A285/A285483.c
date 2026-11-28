/*
 * A285483  a(n) is the smallest positive integer that makes a(n)*A007694(n)-1
 *          a prime number, while a(n) and A007694(n) are coprimes.
 * https://oeis.org/A285483
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search. m = A007694(n) = 2^e2*3^e3, where 2^(e2-1)*3^e3 is the
 *            (n-1)-th 3-smooth number. a(n) is the smallest k in A007310 such
 *            that k*m - 1 is prime. k*m - 1 is held in a multi-limb integer
 *            and tested with trial division, then Miller-Rabin
 * Range:     u8 n <= 290, u16 n <= 10001, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10000 terms through n = 10001 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

typedef uint32_t limb_t;

/* Exponents (e2, e3) of A007694(n) = 2^e2 * 3^e3, for n >= 2 */
static void A285483_exps(idx_t n, unsigned *e2, unsigned *e3) {
    idx_t cnt = n - 1;
    unsigned *ia = (unsigned *)malloc(sizeof(unsigned) * (size_t)cnt);
    unsigned *ja = (unsigned *)malloc(sizeof(unsigned) * (size_t)cnt);
    const double L2 = 0.69314718055994530942, L3 = 1.09861228866810969140;
    idx_t i2 = 0, i3 = 0;
    ia[0] = 0; ja[0] = 0;
    for (idx_t i = 1; i < cnt; i++) {
        unsigned a2 = ia[i2] + 1, b2 = ja[i2];
        unsigned a3 = ia[i3], b3 = ja[i3] + 1;
        if (a2 == a3 && b2 == b3) {
            ia[i] = a2; ja[i] = b2; i2++; i3++;
        } else {
            double v2 = a2 * L2 + b2 * L3, v3 = a3 * L2 + b3 * L3;
            if (v2 < v3) { ia[i] = a2; ja[i] = b2; i2++; }
            else { ia[i] = a3; ja[i] = b3; i3++; }
        }
    }
    *e2 = ia[cnt - 1] + 1;
    *e3 = ja[cnt - 1];
    free(ia); free(ja);
}

static void A285483_mulsmall(limb_t *x, int len, uint32_t f) {
    uint64_t c = 0;
    for (int i = 0; i < len; i++) {
        uint64_t s = (uint64_t)x[i] * f + c;
        x[i] = (limb_t)s; c = s >> 32;
    }
}

static bool A285483_geq(const limb_t *a, const limb_t *b, int L) {
    for (int i = L - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] > b[i];
    }
    return true;
}

static void A285483_sub(limb_t *a, const limb_t *b, int L) {
    int64_t br = 0;
    for (int i = 0; i < L; i++) {
        int64_t s = (int64_t)a[i] - (int64_t)b[i] - br;
        if (s < 0) { s += ((int64_t)1 << 32); br = 1; } else br = 0;
        a[i] = (limb_t)s;
    }
}

static void A285483_montmul(limb_t *r, const limb_t *a, const limb_t *b,
                            const limb_t *N, limb_t n0, int L, limb_t *t) {
    for (int i = 0; i < L + 2; i++) t[i] = 0;
    for (int i = 0; i < L; i++) {
        uint64_t C = 0, s;
        for (int j = 0; j < L; j++) {
            s = (uint64_t)t[j] + (uint64_t)a[j] * b[i] + C;
            t[j] = (limb_t)s; C = s >> 32;
        }
        s = (uint64_t)t[L] + C; t[L] = (limb_t)s; t[L + 1] = (limb_t)(s >> 32);
        limb_t mq = t[0] * n0;
        s = (uint64_t)t[0] + (uint64_t)mq * N[0]; C = s >> 32;
        for (int j = 1; j < L; j++) {
            s = (uint64_t)t[j] + (uint64_t)mq * N[j] + C;
            t[j - 1] = (limb_t)s; C = s >> 32;
        }
        s = (uint64_t)t[L] + C; t[L - 1] = (limb_t)s;
        t[L] = t[L + 1] + (limb_t)(s >> 32);
    }
    if (t[L] || A285483_geq(t, N, L)) A285483_sub(t, N, L);
    for (int i = 0; i < L; i++) r[i] = t[i];
}

/* Miller-Rabin for odd N with L >= 3 limbs */
static bool A285483_mr(const limb_t *N, int L, limb_t *buf) {
    limb_t *R2 = buf, *one = R2 + L, *oneM = one + L, *m1M = oneM + L;
    limb_t *x = m1M + L, *y = x + L, *ab = y + L, *nm1 = ab + L, *t = nm1 + L;
    limb_t inv = N[0];
    for (int i = 0; i < 5; i++) inv *= 2 - N[0] * inv;
    limb_t n0 = (limb_t)(0u - inv);

    for (int i = 0; i < L; i++) R2[i] = 0;
    R2[0] = 1;
    for (int it = 0; it < 64 * L; it++) {
        limb_t carry = 0;
        for (int i = 0; i < L; i++) {
            limb_t nc = R2[i] >> 31;
            R2[i] = (R2[i] << 1) | carry; carry = nc;
        }
        if (carry || A285483_geq(R2, N, L)) A285483_sub(R2, N, L);
    }
    for (int i = 0; i < L; i++) one[i] = 0;
    one[0] = 1;
    A285483_montmul(oneM, one, R2, N, n0, L, t);
    for (int i = 0; i < L; i++) m1M[i] = N[i];
    A285483_sub(m1M, oneM, L);
    for (int i = 0; i < L; i++) nm1[i] = N[i];
    nm1[0] -= 1;

    int s = 0;
    while (((nm1[s / 32] >> (s % 32)) & 1) == 0) s++;
    int top = 32 * L - 1;
    while (((nm1[top / 32] >> (top % 32)) & 1) == 0) top--;

    static const uint32_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int bi = 0; bi < 12; bi++) {
        for (int i = 0; i < L; i++) ab[i] = 0;
        ab[0] = bases[bi];
        A285483_montmul(x, ab, R2, N, n0, L, t);
        for (int i = 0; i < L; i++) y[i] = oneM[i];
        for (int b = top; b >= s; b--) {
            A285483_montmul(y, y, y, N, n0, L, t);
            if ((nm1[b / 32] >> (b % 32)) & 1) A285483_montmul(y, y, x, N, n0, L, t);
        }
        if (memcmp(y, oneM, sizeof(limb_t) * L) == 0 ||
            memcmp(y, m1M, sizeof(limb_t) * L) == 0) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            A285483_montmul(y, y, y, N, n0, L, t);
            if (memcmp(y, m1M, sizeof(limb_t) * L) == 0) { ok = true; break; }
            if (memcmp(y, oneM, sizeof(limb_t) * L) == 0) break;
        }
        if (!ok) return false;
    }
    return true;
}

#define A285483_NP 300

seq_t a(idx_t n) {
    unsigned e2, e3;
    A285483_exps(n, &e2, &e3);

    int Lmax = (int)((e2 + 2 * e3) / 32) + 4;
    limb_t *M = (limb_t *)calloc((size_t)Lmax, sizeof(limb_t));
    limb_t *N = (limb_t *)calloc((size_t)Lmax, sizeof(limb_t));
    limb_t *buf = (limb_t *)calloc((size_t)(10 * Lmax + 4), sizeof(limb_t));

    M[0] = 1;
    for (unsigned i = 0; i < e2; i++) A285483_mulsmall(M, Lmax, 2);
    for (unsigned i = 0; i < e3; i++) A285483_mulsmall(M, Lmax, 3);

    /* small primes and m mod p */
    uint32_t primes[A285483_NP], mres[A285483_NP];
    int np = 0;
    for (uint32_t c = 3; np < A285483_NP; c += 2) {
        bool pr = true;
        for (uint32_t d = 3; d * d <= c; d += 2) if (c % d == 0) { pr = false; break; }
        if (!pr) continue;
        uint64_t r = 1;
        for (unsigned i = 0; i < e2; i++) r = r * 2 % c;
        for (unsigned i = 0; i < e3; i++) r = r * 3 % c;
        primes[np] = c; mres[np] = (uint32_t)r; np++;
    }

    uint64_t k = 1;
    uint64_t step = 4;
    uint64_t result = 0;
    for (;;) {
        for (int i = 0; i < Lmax; i++) N[i] = M[i];
        A285483_mulsmall(N, Lmax, (uint32_t)k);
        /* N -= 1 (N is even and nonzero) */
        for (int i = 0; i < Lmax; i++) {
            if (N[i] != 0) { N[i] -= 1; break; }
            N[i] = 0xFFFFFFFFu;
        }
        int L = Lmax;
        while (L > 0 && N[L - 1] == 0) L--;
        bool prime;
        if (L <= 2) {
            uint64_t v = ((uint64_t)(L >= 2 ? N[1] : 0) << 32) | (L >= 1 ? N[0] : 0);
            prime = v > 1 && is_prime_u64(v);
        } else {
            prime = true;
            for (int i = 0; i < np; i++) {
                if ((k % primes[i]) * mres[i] % primes[i] == 1) { prime = false; break; }
            }
            if (prime) prime = A285483_mr(N, L, buf);
        }
        if (prime) { result = k; break; }
        k += step;
        step = 6 - step;
    }

    free(M); free(N); free(buf);
    return (seq_t)result;
}
