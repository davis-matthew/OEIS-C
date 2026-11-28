/*
 * A285220  Indices of primes in A006128.
 * https://oeis.org/A285220
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: A006128(m) = d(m) + Sum_{k>=1}
 *            (-1)^(k+1)*(A006128(m-k(3k-1)/2) + A006128(m-k(3k+1)/2)),
 *            A006128(0) = 0 (this is P(x)*D(x) multiplied through by the
 *            Euler pentagonal product); a(n) = n-th m with A006128(m) prime,
 *            found by trial division plus strong probable-prime tests to
 *            bases 2 and 3 on...
 * Range:     u8 n <= 12, u16 n <= 205, u32 n <= 257, u64 n <= 257,
 *            u128 n <= 257, big any n
 * Validated: full, pass, 257 terms through n = 257 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 A_u128;

static uint64_t **A_Q = 0;
static int *A_L = 0;
static idx_t A_qcap = 0, A_qn = 0;
static idx_t *A_found = 0;
static idx_t A_cnt = 0, A_fcap = 0;

static uint32_t A_gmod[200];
static int A_gstart[201];
static uint32_t A_gp[200];
static int A_ng = 0;
static bool A_ginit = false;

static uint64_t *A_tbuf = 0, *A_w1 = 0, *A_w2 = 0, *A_w3 = 0, *A_w4 = 0;
static int A_tcap = 0;

static idx_t A_divcount(idx_t m) {
    idx_t c = 0;
    for (idx_t i = 1; i * i <= m; i++)
        if (m % i == 0) c += (i * i == m) ? 1 : 2;
    return c;
}

static void A_init_groups(void) {
    int np = 0;
    A_ng = 0;
    uint64_t prod = 1;
    A_gstart[0] = 0;
    for (uint32_t p = 3; p < 1000; p += 2) {
        bool pr = true;
        for (uint32_t q = 3; q * q <= p; q += 2)
            if (p % q == 0) { pr = false; break; }
        if (!pr) continue;
        if (prod * p >= ((uint64_t)1 << 32)) {
            A_gmod[A_ng] = (uint32_t)prod;
            A_ng++;
            A_gstart[A_ng] = np;
            prod = 1;
        }
        prod *= p;
        A_gp[np++] = p;
    }
    if (prod > 1) {
        A_gmod[A_ng] = (uint32_t)prod;
        A_ng++;
        A_gstart[A_ng] = np;
    }
    A_ginit = true;
}

static uint64_t A_mulm(uint64_t x, uint64_t y, uint64_t m) {
    return (uint64_t)((A_u128)x * y % m);
}

static bool A_isprime64(uint64_t n) {
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int r = 0;
    while (!(d & 1)) { d >>= 1; r++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = 1, b = bases[i], e = d;
        while (e) {
            if (e & 1) x = A_mulm(x, b, n);
            b = A_mulm(b, b, n);
            e >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int j = 1; j < r; j++) {
            x = A_mulm(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static int A_cmp(const uint64_t *x, const uint64_t *y, int s) {
    for (int i = s - 1; i >= 0; i--) {
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    }
    return 0;
}

static void A_subn(uint64_t *x, const uint64_t *y, int s) {
    uint64_t br = 0;
    for (int i = 0; i < s; i++) {
        uint64_t yi = y[i] + br;
        uint64_t nb = (yi < br) || (x[i] < yi);
        x[i] -= yi;
        br = nb;
    }
}

static void A_addmod(uint64_t *r, const uint64_t *x, const uint64_t *y,
                     const uint64_t *N, int s) {
    uint64_t c = 0;
    for (int i = 0; i < s; i++) {
        A_u128 z = (A_u128)x[i] + y[i] + c;
        r[i] = (uint64_t)z;
        c = (uint64_t)(z >> 64);
    }
    if (c || A_cmp(r, N, s) >= 0) A_subn(r, N, s);
}

static void A_montmul(uint64_t *r, const uint64_t *x, const uint64_t *y,
                      const uint64_t *N, uint64_t ninv, int s) {
    uint64_t *t = A_tbuf;
    for (int j = 0; j < s + 2; j++) t[j] = 0;
    for (int i = 0; i < s; i++) {
        uint64_t C = 0;
        uint64_t yi = y[i];
        for (int j = 0; j < s; j++) {
            A_u128 z = (A_u128)x[j] * yi + t[j] + C;
            t[j] = (uint64_t)z;
            C = (uint64_t)(z >> 64);
        }
        A_u128 z = (A_u128)t[s] + C;
        t[s] = (uint64_t)z;
        t[s + 1] = (uint64_t)(z >> 64);
        uint64_t mq = t[0] * ninv;
        z = (A_u128)mq * N[0] + t[0];
        C = (uint64_t)(z >> 64);
        for (int j = 1; j < s; j++) {
            z = (A_u128)mq * N[j] + t[j] + C;
            t[j - 1] = (uint64_t)z;
            C = (uint64_t)(z >> 64);
        }
        z = (A_u128)t[s] + C;
        t[s - 1] = (uint64_t)z;
        t[s] = t[s + 1] + (uint64_t)(z >> 64);
    }
    if (t[s] || A_cmp(t, N, s) >= 0) A_subn(t, N, s);
    for (int j = 0; j < s; j++) r[j] = t[j];
}

static void A_ensure_tmp(int s) {
    if (s + 2 <= A_tcap) return;
    int nc = 2 * (s + 2);
    free(A_tbuf); free(A_w1); free(A_w2); free(A_w3); free(A_w4);
    A_tbuf = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
    A_w1 = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
    A_w2 = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
    A_w3 = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
    A_w4 = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
    A_tcap = nc;
}

/* strong probable-prime test to base b (2 or 3); N odd, s >= 2 limbs, top limb nonzero */
static bool A_sprp(const uint64_t *N, int s, int b) {
    uint64_t *one = A_w1, *mone = A_w2, *x = A_w3, *y = A_w4;
    uint64_t inv = N[0];
    for (int i = 0; i < 6; i++) inv *= 2 - N[0] * inv;
    uint64_t ninv = (uint64_t)0 - inv;
    for (int i = 0; i < s; i++) one[i] = 0;
    one[0] = 1;
    for (int i = 0; i < 64 * s; i++) A_addmod(one, one, one, N, s);
    for (int i = 0; i < s; i++) mone[i] = N[i];
    A_subn(mone, one, s);
    int r = 0;
    {
        int i = 0;
        uint64_t w = N[0] & ~(uint64_t)1;
        while (w == 0) { i++; w = N[i]; }
        int c = 0;
        while (!(w & 1)) { w >>= 1; c++; }
        r = 64 * i + c;
    }
    int top = 64 * (s - 1);
    {
        uint64_t w = N[s - 1];
        while (w > 1) { w >>= 1; top++; }
    }
    for (int i = 0; i < s; i++) x[i] = one[i];
    for (int bit = top; bit >= r; bit--) {
        A_montmul(x, x, x, N, ninv, s);
        if ((N[bit / 64] >> (bit % 64)) & 1) {
            if (b == 2) {
                A_addmod(x, x, x, N, s);
            } else {
                A_addmod(y, x, x, N, s);
                A_addmod(x, y, x, N, s);
            }
        }
    }
    if (A_cmp(x, one, s) == 0 || A_cmp(x, mone, s) == 0) return true;
    for (int i = 1; i < r; i++) {
        A_montmul(x, x, x, N, ninv, s);
        if (A_cmp(x, mone, s) == 0) return true;
        if (A_cmp(x, one, s) == 0) return false;
    }
    return false;
}

static bool A_isprime_big(const uint64_t *x, int L) {
    if (L == 1) return A_isprime64(x[0]);
    if (!(x[0] & 1)) return false;
    if (!A_ginit) A_init_groups();
    for (int g = 0; g < A_ng; g++) {
        uint64_t G = A_gmod[g], r = 0;
        for (int i = L - 1; i >= 0; i--) {
            r = ((r << 32) | (x[i] >> 32)) % G;
            r = ((r << 32) | (x[i] & 0xffffffffu)) % G;
        }
        for (int k = A_gstart[g]; k < A_gstart[g + 1]; k++)
            if (r % A_gp[k] == 0) return false;
    }
    A_ensure_tmp(L);
    if (!A_sprp(x, L, 2)) return false;
    return A_sprp(x, L, 3);
}

static void A_add_into(uint64_t *acc, int L, const uint64_t *x, int lx) {
    uint64_t c = 0;
    int j = 0;
    for (; j < lx; j++) {
        A_u128 z = (A_u128)acc[j] + x[j] + c;
        acc[j] = (uint64_t)z;
        c = (uint64_t)(z >> 64);
    }
    for (; c && j < L; j++) {
        acc[j] += c;
        c = (acc[j] == 0);
    }
}

static void A_compute(idx_t m) {
    if (m >= A_qcap) {
        idx_t nc = A_qcap ? 2 * A_qcap : 1024;
        uint64_t **nq = (uint64_t **)malloc((size_t)nc * sizeof(uint64_t *));
        int *nl = (int *)malloc((size_t)nc * sizeof(int));
        for (idx_t i = 0; i < A_qn; i++) { nq[i] = A_Q[i]; nl[i] = A_L[i]; }
        free(A_Q); free(A_L);
        A_Q = nq; A_L = nl; A_qcap = nc;
    }
    if (m == 0) {
        A_Q[0] = (uint64_t *)malloc(sizeof(uint64_t));
        A_Q[0][0] = 0;
        A_L[0] = 1;
        return;
    }
    int L = A_L[m - 1] + 1;
    uint64_t *pos = (uint64_t *)malloc((size_t)L * sizeof(uint64_t));
    uint64_t *neg = (uint64_t *)malloc((size_t)L * sizeof(uint64_t));
    for (int i = 0; i < L; i++) { pos[i] = 0; neg[i] = 0; }
    pos[0] = (uint64_t)A_divcount(m);
    for (idx_t k = 1;; k++) {
        idx_t g1 = k * (3 * k - 1) / 2;
        if (g1 > m) break;
        uint64_t *tgt = (k & 1) ? pos : neg;
        A_add_into(tgt, L, A_Q[m - g1], A_L[m - g1]);
        idx_t g2 = g1 + k;
        if (g2 <= m) A_add_into(tgt, L, A_Q[m - g2], A_L[m - g2]);
    }
    A_subn(pos, neg, L);
    free(neg);
    while (L > 1 && pos[L - 1] == 0) L--;
    A_Q[m] = pos;
    A_L[m] = L;
}

seq_t a(idx_t n) {
    while (A_cnt < n) {
        idx_t m = A_qn;
        A_compute(m);
        A_qn++;
        if (m >= 1 && A_isprime_big(A_Q[m], A_L[m])) {
            if (A_cnt >= A_fcap) {
                idx_t nf = A_fcap ? 2 * A_fcap : 64;
                idx_t *t = (idx_t *)malloc((size_t)nf * sizeof(idx_t));
                for (idx_t i = 0; i < A_cnt; i++) t[i] = A_found[i];
                free(A_found);
                A_found = t;
                A_fcap = nf;
            }
            A_found[A_cnt++] = m;
        }
    }
    return (seq_t)A_found[n - 1];
}
