/*
 * A175794  a(n) = Sum_{k=1..n} (-1)^A001620(k).
 * https://oeis.org/A175794
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, obsc, less, base
 * Formula:   a(n) = Sum_{k=1..n} (-1)^d(k), where d(k) is the k-th decimal
 *            digit of Euler's constant gamma = 0.5772156649... (A001620).
 *            Digits are computed by the Brent-McMillan algorithm in binary
 *            fixed-point big integers (gamma = U/V - ln n)
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static int *g_pref = 0;
static uint64_t g_cap = 0;

static void bg_mul(uint32_t *x, int *hx, uint64_t mult) {
    uint64_t carry = 0;
    for (int i = 0; i <= *hx; i++) {
        uint64_t p = (uint64_t)x[i] * mult + carry;
        x[i] = (uint32_t)p;
        carry = p >> 32;
    }
    if (carry) { (*hx)++; x[*hx] = (uint32_t)carry; }
}

static void bg_div(uint32_t *x, int *hx, uint64_t d) {
    uint64_t rem = 0;
    for (int i = *hx; i >= 0; i--) {
        uint64_t cur = (rem << 32) | x[i];
        x[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
    while (*hx > 0 && x[*hx] == 0) (*hx)--;
}

static void bg_add(uint32_t *x, int *hx, const uint32_t *y, int hy) {
    uint64_t c = 0;
    int i;
    for (i = 0; i <= hy; i++) {
        c += (uint64_t)x[i] + y[i];
        x[i] = (uint32_t)c;
        c >>= 32;
    }
    for (; c; i++) {
        c += x[i];
        x[i] = (uint32_t)c;
        c >>= 32;
    }
    if (i - 1 > *hx) *hx = i - 1;
}

/* out = sum_{k>=0} 1/((2k+1) b^(2k+1)), fixed point with G fractional limbs, len G+2 */
static void atanh_inv(int G, uint32_t b, uint32_t *out) {
    int L = G + 2;
    uint32_t *t = (uint32_t *)calloc(L + 1, 4);
    uint32_t *term = (uint32_t *)calloc(L + 1, 4);
    int ht = G, ho = 0;
    t[G] = 1;
    bg_div(t, &ht, b);
    for (uint64_t k = 0;; k++) {
        if (ht == 0 && t[0] == 0) break;
        memcpy(term, t, (size_t)(ht + 1) * 4);
        int hterm = ht;
        bg_div(term, &hterm, 2 * k + 1);
        bg_add(out, &ho, term, hterm);
        bg_div(t, &ht, (uint64_t)b * b);
    }
    free(t);
    free(term);
}

static void compute(uint64_t D) {
    double need = 0.5772 * (double)(D + 30);
    uint32_t n = 0;
    int e2 = 0, c3 = 0;
    for (int j = 0;; j++) {
        if ((double)(1u << j) >= need) { n = 1u << j; e2 = j; c3 = 0; break; }
        if (3.0 * (double)(1u << j) >= need) { n = 3u << j; e2 = j + 1; c3 = 1; break; }
    }
    uint64_t n2 = (uint64_t)n * n;
    int I = (int)(2.0 * n * 1.4427 / 32.0) + 4;
    int F = (int)((double)D * 3.3219 / 32.0) + 6;
    int T = I + F, G = F;
    uint32_t *A = (uint32_t *)calloc(T + 2, 4);
    uint32_t *B = (uint32_t *)calloc(T + 2, 4);
    uint32_t *U = (uint32_t *)calloc(T + 2, 4);
    uint32_t *V = (uint32_t *)calloc(T + 2, 4);
    int hA = 0, hB = F, hU = 0, hV = F;
    B[F] = 1; V[F] = 1;
    uint32_t N = (uint32_t)(3.7 * n) + 20;
    for (uint32_t k = 1; k <= N; k++) {
        bg_mul(B, &hB, n2);
        if (k < 65536) bg_div(B, &hB, (uint64_t)k * k);
        else { bg_div(B, &hB, k); bg_div(B, &hB, k); }
        bg_mul(A, &hA, n2);
        bg_div(A, &hA, k);
        bg_add(A, &hA, B, hB);
        bg_div(A, &hA, k);
        bg_add(U, &hU, A, hA);
        bg_add(V, &hV, B, hB);
        if (hB == 0 && B[0] == 0 && hA == 0 && A[0] == 0) break;
    }
    /* W = U * 2^(32G) / V via Knuth D */
    int m = hV + 1;
    int nn = T + G;
    uint32_t *un = (uint32_t *)calloc(nn + 2, 4);
    uint32_t *vn = (uint32_t *)calloc(m + 1, 4);
    uint32_t *q = (uint32_t *)calloc(nn + 2, 4);
    int s = 0;
    while (!((V[m - 1] << s) & 0x80000000u)) s++;
    for (int i = m - 1; i > 0; i--)
        vn[i] = s ? ((V[i] << s) | (V[i - 1] >> (32 - s))) : V[i];
    vn[0] = V[0] << s;
    uint32_t *u0 = (uint32_t *)calloc(nn + 2, 4);
    for (int i = 0; i < T; i++) u0[i + G] = U[i];
    un[nn] = s ? (u0[nn - 1] >> (32 - s)) : 0;
    for (int i = nn - 1; i > 0; i--)
        un[i] = s ? ((u0[i] << s) | (u0[i - 1] >> (32 - s))) : u0[i];
    un[0] = u0[0] << s;
    const uint64_t BASE = 4294967296ULL;
    for (int j = nn - m; j >= 0; j--) {
        uint64_t num = ((uint64_t)un[j + m] << 32) | un[j + m - 1];
        uint64_t qhat = num / vn[m - 1];
        uint64_t rhat = num % vn[m - 1];
        while (qhat >= BASE || qhat * vn[m - 2] > ((rhat << 32) | un[j + m - 2])) {
            qhat--;
            rhat += vn[m - 1];
            if (rhat >= BASE) break;
        }
        int64_t borrow = 0;
        uint64_t carry = 0;
        for (int i = 0; i < m; i++) {
            uint64_t p = qhat * vn[i] + carry;
            carry = p >> 32;
            int64_t t = (int64_t)un[i + j] - (int64_t)(p & 0xffffffffULL) - borrow;
            un[i + j] = (uint32_t)t;
            borrow = t < 0 ? 1 : 0;
        }
        int64_t t = (int64_t)un[j + m] - (int64_t)carry - borrow;
        un[j + m] = (uint32_t)t;
        if (t < 0) {
            qhat--;
            uint64_t c = 0;
            for (int i = 0; i < m; i++) {
                c += (uint64_t)un[i + j] + vn[i];
                un[i + j] = (uint32_t)c;
                c >>= 32;
            }
            un[j + m] += (uint32_t)c;
        }
        q[j] = (uint32_t)qhat;
    }
    /* ln n */
    int L = G + 2;
    uint32_t *l2 = (uint32_t *)calloc(L + 1, 4);
    uint32_t *lnn = (uint32_t *)calloc(L + 1, 4);
    int h2 = L - 1, hl = 0;
    atanh_inv(G, 3, l2);
    bg_mul(l2, &h2, 2);
    /* lnn = e2 * ln2 */
    {
        uint64_t carry = 0;
        for (int i = 0; i < L; i++) {
            uint64_t p = (uint64_t)l2[i] * (uint64_t)e2 + carry;
            lnn[i] = (uint32_t)p;
            carry = p >> 32;
        }
    }
    if (c3) {
        uint32_t *l5 = (uint32_t *)calloc(L + 1, 4);
        int h5 = L - 1;
        atanh_inv(G, 5, l5);
        bg_mul(l5, &h5, 2);
        for (int i = h5 + 1; i < L; i++) l5[i] = l5[i];
        bg_add(lnn, &hl, l5, L - 1 < h5 ? L - 1 : h5);
        free(l5);
    }
    /* gamma = W - ln n */
    uint32_t *x = (uint32_t *)calloc(G + 2, 4);
    {
        int64_t borrow = 0;
        for (int i = 0; i < L; i++) {
            int64_t t = (int64_t)q[i] - (int64_t)lnn[i] - borrow;
            x[i] = (uint32_t)t;
            borrow = t < 0 ? 1 : 0;
        }
    }
    free(g_pref);
    int *pref = (int *)malloc((D + 20) * sizeof(int));
    pref[0] = 0;
    uint64_t pos = 0;
    while (pos < D) {
        uint64_t carry = 0;
        for (int i = 0; i < G; i++) {
            uint64_t p = (uint64_t)x[i] * 1000000000ULL + carry;
            x[i] = (uint32_t)p;
            carry = p >> 32;
        }
        unsigned dg[9];
        uint64_t c = carry;
        for (int j = 8; j >= 0; j--) { dg[j] = (unsigned)(c % 10); c /= 10; }
        for (int j = 0; j < 9 && pos < D; j++) {
            pos++;
            pref[pos] = pref[pos - 1] + ((dg[j] & 1) ? -1 : 1);
        }
    }
    g_pref = pref;
    g_cap = D;
    free(A); free(B); free(U); free(V);
    free(un); free(vn); free(q); free(u0);
    free(l2); free(lnn); free(x);
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (n > g_cap) {
        uint64_t nd = (uint64_t)n + 50;
        uint64_t g = g_cap + g_cap / 4;
        if (g > nd) nd = g;
        if (nd < 300) nd = 300;
        compute(nd);
    }
    return (seq_t)g_pref[n];
}
