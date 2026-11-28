/*
 * A144962  Eigentriangle, row sums = A000084.
 * https://oeis.org/A144962
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A001572(n-k+1) * A000084(k-1), 1<=k<=n (A000084 with
 *            a(0)=1, a(1)=1, a(2)=2, ...); read by rows, a(m) = T(n,k) with m
 *            = n(n-1)/2 + k
 * Range:     u8 n <= 36, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

/* ---------------- A000084 ---------------- */
static seq_t a84_small(idx_t n)
{
    seq_t P[130];
    seq_t C[130];
    idx_t i, k, j, m;
    for (i = 0; i <= n; i++)
        P[i] = 0;
    P[0] = 1;
    for (k = 1; k <= n; k++) {
        seq_t b = (k == 1) ? (seq_t)1 : P[k];
        idx_t J = n / k;
        C[0] = 1;
        for (j = 1; j <= J; j++) {
            unsigned long long r = (unsigned long long)(C[j - 1] % (seq_t)j);
            unsigned long long g = gcd_u64(r, (unsigned long long)j);
            seq_t num = b + (seq_t)(j - 1);
            C[j] = (C[j - 1] / (seq_t)g) * (num / (seq_t)(j / g));
        }
        for (m = n; m >= k; m--) {
            seq_t add = 0;
            for (j = 1; j * k <= m; j++)
                add += C[j] * P[m - j * k];
            P[m] += add;
        }
    }
    return P[n];
}

#define A84_MAXN 30000

static seq_t a84_A[A84_MAXN + 1];
static seq_t a84_B[A84_MAXN + 1];
static seq_t a84_D[A84_MAXN + 1];
static idx_t a84_top = 0;

static seq_t a84_big(idx_t n)
{
    if (a84_top == 0) {
        a84_A[0] = 1;
        a84_A[1] = 1;
        a84_B[1] = 1;
        a84_D[1] = 1;
        a84_top = 1;
    }
    while (a84_top < n) {
        idx_t m = a84_top + 1;
        seq_t s = 0;
        seq_t t;
        idx_t q, k;
        for (q = 1; q <= m / 2; q++)
            if (m % q == 0)
                s += a84_B[q] * (seq_t)q;
        t = s;
        for (k = 1; k < m; k++)
            t += a84_D[k] * a84_A[m - k];
        a84_A[m] = t * 2 / (seq_t)m;
        a84_B[m] = a84_A[m] / 2;
        a84_D[m] = s + a84_B[m] * (seq_t)m;
        a84_top = m;
    }
    return a84_A[n];
}

static seq_t A000084_a(idx_t n)
{
    seq_t x = 1;
    int w = 0;
    while (w < 300 && x != 0) {
        x = x * 2;
        w++;
    }
    if (n == 0)
        return 1;
    if (w < 300) {
        if (n > (idx_t)w || n > 128)
            return 0;
        return a84_small(n);
    }
    return a84_big(n);
}

/* ---------------- A001572 ---------------- */
static int a1572_fixed(void) {
    seq_t x = 1;
    int i;
    for (i = 0; i < 200; i++) x = x * 2;
    return x == 0;
}

static seq_t *a1572_regrow(seq_t *old, idx_t oldlen, idx_t newcap) {
    seq_t *p = mem_new(seq_t, newcap);
    idx_t i;
    for (i = 0; i < newcap; i++) p[i] = 0;
    for (i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

typedef unsigned __int128 a1572_u;
static a1572_u *F_s = NULL, *F_b = NULL, *F_c = NULL, *F_a = NULL;
static idx_t F_len = 0, F_cap = 0;

static a1572_u a1572_inv(a1572_u m) {
    a1572_u x = m;
    int i;
    for (i = 0; i < 7; i++) x *= (a1572_u)2 - m * x;
    return x;
}

static void a1572_fixed_extend(idx_t n) {
    idx_t i, k;
    if (n >= F_cap) {
        idx_t nc = F_cap * 2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 16) nc = 16;
        F_s = (a1572_u *)realloc(F_s, nc * sizeof(a1572_u));
        F_b = (a1572_u *)realloc(F_b, nc * sizeof(a1572_u));
        F_c = (a1572_u *)realloc(F_c, nc * sizeof(a1572_u));
        F_a = (a1572_u *)realloc(F_a, nc * sizeof(a1572_u));
        F_cap = nc;
    }
    if (F_len == 0) {
        F_s[0] = 0; F_b[0] = 0; F_c[0] = 0; F_a[0] = 1;
        F_s[1] = 1; F_b[1] = 1; F_c[1] = 1; F_a[1] = 1;
        F_len = 2;
    }
    for (i = F_len; i <= n; i++) {
        a1572_u R = 0, D = 0, T, S = 0;
        idx_t m = i;
        int v = 0;
        for (k = 1; k < i; k++) R += F_c[k] * F_b[i - k];
        for (k = 1; k <= i / 2; k++)
            if (i % k == 0) D += (a1572_u)k * F_s[k];
        T = R + D;
        while ((m & 1) == 0) { m >>= 1; v++; }
        F_s[i] = (T >> v) * a1572_inv((a1572_u)m);
        F_c[i] = D + (a1572_u)i * F_s[i];
        F_b[i] = 2 * F_s[i];
        for (k = 1; k < i; k++) S += F_a[k] * F_b[i - k];
        F_a[i] = F_b[i] - S;
    }
    F_len = n + 1;
}

static seq_t *B_s = NULL, *B_b = NULL, *B_c = NULL, *B_a = NULL;
static idx_t B_len = 0, B_cap = 0;

static void a1572_big_extend(idx_t n) {
    idx_t i, k;
    if (n >= B_cap) {
        idx_t nc = B_cap * 2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 16) nc = 16;
        B_s = a1572_regrow(B_s, B_len, nc);
        B_b = a1572_regrow(B_b, B_len, nc);
        B_c = a1572_regrow(B_c, B_len, nc);
        B_a = a1572_regrow(B_a, B_len, nc);
        B_cap = nc;
    }
    if (B_len == 0) {
        B_s[0] = 0; B_b[0] = 0; B_c[0] = 0; B_a[0] = 1;
        B_s[1] = 1; B_b[1] = 1; B_c[1] = 1; B_a[1] = 1;
        B_len = 2;
    }
    for (i = B_len; i <= n; i++) {
        seq_t R = 0, D = 0, S = 0;
        for (k = 1; k < i; k++) R += B_c[k] * B_b[i - k];
        for (k = 1; k <= i / 2; k++)
            if (i % k == 0) D += (seq_t)k * B_s[k];
        B_s[i] = (R + D) / (seq_t)i;
        B_c[i] = D + (seq_t)i * B_s[i];
        B_b[i] = B_s[i] * 2;
        for (k = 1; k < i; k++) S += B_a[k] * B_b[i - k];
        B_a[i] = B_b[i] - S;
    }
    B_len = n + 1;
}

static seq_t A001572_a(idx_t n) {
    static int mode = -1;
    if (mode < 0) mode = a1572_fixed();
    if (n == 0) return 1;
    if (mode) {
        a1572_u v;
        seq_t r;
        int i;
        if (n >= F_len) a1572_fixed_extend(n);
        v = F_a[n];
        r = (seq_t)(uint64_t)(v >> 64);
        for (i = 0; i < 8; i++) r = r * (seq_t)256;
        r = r + (seq_t)(uint64_t)v;
        return r;
    } else {
        if (n >= B_len) a1572_big_extend(n);
        return B_a[n];
    }
}

seq_t a(idx_t n)
{
    idx_t r = 1, k;
    while (r * (r + 1) / 2 < n) r++;
    k = n - r * (r - 1) / 2;
    return A001572_a(r - k + 1) * A000084_a(k - 1);
}
