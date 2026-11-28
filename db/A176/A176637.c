/*
 * A176637  Partial sums of A000614.
 * https://oeis.org/A176637
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A000614(k), where A000614(k) is the number
 *            of orbits of Boolean functions of k variables under AG(k,2)
 *            combined with output complementation. It is computed with
 *            Burnside's lemma: sum over the conjugacy classes of GL(k,2),
 *            using rational canonical forms and class sizes from the...
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 6, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A176637_L 24
typedef struct { uint32_t w[A176637_L]; } a176637_bn;

static void a176637_zero(a176637_bn *x) { for (int i = 0; i < A176637_L; i++) x->w[i] = 0; }
static void a176637_add(a176637_bn *x, const a176637_bn *y) {
    uint64_t c = 0;
    for (int i = 0; i < A176637_L; i++) {
        uint64_t s = (uint64_t)x->w[i] + y->w[i] + c;
        x->w[i] = (uint32_t)s; c = s >> 32;
    }
}
static void a176637_mulu(a176637_bn *x, uint32_t m) {
    uint64_t c = 0;
    for (int i = 0; i < A176637_L; i++) {
        uint64_t s = (uint64_t)x->w[i] * m + c;
        x->w[i] = (uint32_t)s; c = s >> 32;
    }
}
static void a176637_divu(a176637_bn *x, uint32_t m) {
    uint64_t r = 0;
    for (int i = A176637_L - 1; i >= 0; i--) {
        uint64_t cur = (r << 32) | x->w[i];
        x->w[i] = (uint32_t)(cur / m); r = cur % m;
    }
}
static void a176637_shl(a176637_bn *x, int k) {
    int ws = k / 32, bs = k % 32;
    for (int i = A176637_L - 1; i >= 0; i--) {
        uint32_t v = 0;
        int s = i - ws;
        if (s >= 0) {
            v = x->w[s] << bs;
            if (bs && s - 1 >= 0) v |= x->w[s - 1] >> (32 - bs);
        }
        x->w[i] = v;
    }
}
static void a176637_shr(a176637_bn *x, int k) {
    int ws = k / 32, bs = k % 32;
    for (int i = 0; i < A176637_L; i++) {
        uint32_t v = 0;
        int s = i + ws;
        if (s < A176637_L) {
            v = x->w[s] >> bs;
            if (bs && s + 1 < A176637_L) v |= x->w[s + 1] << (32 - bs);
        }
        x->w[i] = v;
    }
}
static void a176637_addpow2(a176637_bn *x, int k) {
    a176637_bn t; a176637_zero(&t);
    t.w[k / 32] = (uint32_t)1 << (k % 32);
    a176637_add(x, &t);
}

static int a176637_n;
static int a176637_nirr;
static uint32_t a176637_irr[200];
static int a176637_irrd[200];
static int a176637_blkpi[16], a176637_blke[16], a176637_nblk;
static a176637_bn a176637_T;
static int a176637_img[1024], a176637_vis[1024], a176637_stamp;

static int a176637_deg(uint32_t p) { int d = -1; while (p) { d++; p >>= 1; } return d; }
static uint32_t a176637_pmod(uint32_t a, uint32_t b) {
    int db = a176637_deg(b);
    while (a && a176637_deg(a) >= db) a ^= b << (a176637_deg(a) - db);
    return a;
}
static uint32_t a176637_pmul(uint32_t a, uint32_t b) {
    uint32_t r = 0;
    while (b) { if (b & 1) r ^= a; a <<= 1; b >>= 1; }
    return r;
}

static void a176637_build_irr(int n) {
    a176637_nirr = 0;
    a176637_irr[a176637_nirr] = 3; a176637_irrd[a176637_nirr++] = 1;
    for (int d = 2; d <= n; d++) {
        for (uint32_t p = ((uint32_t)1 << d) | 1; p < ((uint32_t)1 << (d + 1)); p += 2) {
            bool ok = true;
            for (uint32_t q = 2; q < ((uint32_t)1 << (d / 2 + 1)); q++)
                if (a176637_pmod(p, q) == 0) { ok = false; break; }
            if (ok) { a176637_irr[a176637_nirr] = p; a176637_irrd[a176637_nirr++] = d; }
        }
    }
}

static void a176637_process(void) {
    int n = a176637_n;
    uint32_t col[16];
    int off = 0;
    for (int b = 0; b < a176637_nblk; b++) {
        uint32_t P = 1;
        for (int e = 0; e < a176637_blke[b]; e++) P = a176637_pmul(P, a176637_irr[a176637_blkpi[b]]);
        int D = a176637_deg(P);
        for (int i = 0; i < D - 1; i++) col[off + i] = (uint32_t)1 << (off + i + 1);
        uint32_t last = 0;
        for (int j = 0; j < D; j++) if ((P >> j) & 1) last |= (uint32_t)1 << (off + j);
        col[off + D - 1] = last;
        off += D;
    }
    int N = 1 << n;
    a176637_img[0] = 0;
    for (int i = 0; i < n; i++)
        for (int x = 0; x < (1 << i); x++) a176637_img[x | (1 << i)] = a176637_img[x] ^ (int)col[i];

    a176637_bn S; a176637_zero(&S);
    for (int b = 0; b < N; b++) {
        a176637_stamp++;
        int c = 0; bool even = true;
        for (int x0 = 0; x0 < N; x0++) {
            if (a176637_vis[x0] == a176637_stamp) continue;
            int len = 0, x = x0;
            do { a176637_vis[x] = a176637_stamp; x = a176637_img[x] ^ b; len++; } while (x != x0);
            c++;
            if (len & 1) even = false;
        }
        a176637_addpow2(&S, c);          /* fixed by g */
        if (even) a176637_addpow2(&S, c); /* fixed by g composed with complement */
    }

    /* centralizer order */
    uint32_t fac[400]; int nf = 0; int sC = 0;
    int g0 = 0;
    while (g0 < a176637_nblk) {
        int g1 = g0;
        while (g1 < a176637_nblk && a176637_blkpi[g1] == a176637_blkpi[g0]) g1++;
        int d = a176637_irrd[a176637_blkpi[g0]];
        int maxe = a176637_blke[g0];
        int lam[20];
        for (int i = 1; i <= maxe + 1; i++) lam[i] = 0;
        for (int i = 1; i <= maxe; i++)
            for (int k = g0; k < g1; k++) if (a176637_blke[k] >= i) lam[i]++;
        int sumsq = 0, sumk = 0;
        for (int i = 1; i <= maxe; i++) {
            sumsq += lam[i] * lam[i];
            int m = lam[i] - lam[i + 1];
            for (int k = 1; k <= m; k++) {
                fac[nf++] = ((uint32_t)1 << (d * k)) - 1;
                sumk += k;
            }
        }
        sC += d * (sumsq - sumk);
        g0 = g1;
    }
    int sGL = n * (n - 1) / 2;
    for (int j = 1; j <= n; j++) a176637_mulu(&S, ((uint32_t)1 << j) - 1);
    a176637_shl(&S, sGL);
    for (int i = 0; i < nf; i++) a176637_divu(&S, fac[i]);
    a176637_shr(&S, sC);
    a176637_add(&a176637_T, &S);
}

static void a176637_rec(int pi, int rem, int maxe) {
    if (rem == 0) { a176637_process(); return; }
    if (pi >= a176637_nirr) return;
    a176637_rec(pi + 1, rem, 1000);
    int d = a176637_irrd[pi];
    for (int e = 1; e <= maxe && d * e <= rem; e++) {
        a176637_blkpi[a176637_nblk] = pi; a176637_blke[a176637_nblk] = e; a176637_nblk++;
        a176637_rec(pi, rem - d * e, e);
        a176637_nblk--;
    }
}

static bool a176637_have[12];
static a176637_bn a176637_tc[12];

static void a176637_compute(int n) {
    if (a176637_have[n]) return;
    a176637_n = n;
    a176637_build_irr(n);
    a176637_zero(&a176637_T);
    a176637_nblk = 0;
    a176637_rec(0, n, 1000);
    a176637_bn T = a176637_T;
    for (int j = 1; j <= n; j++) a176637_divu(&T, ((uint32_t)1 << j) - 1);
    a176637_shr(&T, n * (n - 1) / 2 + n + 1);
    a176637_tc[n] = T;
    a176637_have[n] = true;
}

seq_t a(idx_t n) {
    if (n < 1 || n > 9) return (seq_t)0;
    a176637_bn tot; a176637_zero(&tot);
    for (int k = 1; k <= (int)n; k++) {
        a176637_compute(k);
        a176637_add(&tot, &a176637_tc[k]);
    }
    seq_t r = 0;
    for (int i = A176637_L * 4 - 1; i >= 0; i--) {
        unsigned byte = (tot.w[i / 4] >> (8 * (i % 4))) & 255u;
        r = r * 256 + (seq_t)byte;
    }
    return r;
}
