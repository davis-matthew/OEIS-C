/*
 * A035079  Weigh transform of A007561.
 * https://oeis.org/A035079
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Prod_{k>=1} (1+x^k)^A007561(k), a(0)=1 (Weigh
 *            transform of A007561)
 * Range:     u8 n <= 8, u16 n <= 13, u32 n <= 23, u64 n <= 42, u128 n <= 79,
 *            big any n
 * Validated: full, pass, 601 terms through n = 600 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A7561_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A7561_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static void A7561_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static bool A7561_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static void A7561_ecomp(seq_t *u, idx_t m, seq_t *P, seq_t *Ng)
{
    idx_t d;
    seq_t p = 0, q = 0;
    for (d = 1; d * d <= m; d++) {
        if (m % d == 0) {
            idx_t e = m / d;
            seq_t v = (seq_t)d * u[d];
            if (e & 1) p += v; else q += v;
            if (e != d) {
                v = (seq_t)e * u[e];
                if (d & 1) p += v; else q += v;
            }
        }
    }
    P[m] = p; Ng[m] = q;
}

static seq_t A7561_wstep(seq_t *w, seq_t *P, seq_t *Ng, idx_t m)
{
    seq_t sp = 0, sn = 0;
    idx_t k;
    for (k = 1; k <= m; k++) {
        if (P[k] != 0) sp += P[k] * w[m - k];
        if (Ng[k] != 0) sn += Ng[k] * w[m - k];
    }
    return (sp - sn) / (seq_t)m;
}

static void A7561_mulfac(seq_t *P, idx_t N, idx_t k, seq_t m, seq_t *bin)
{
    idx_t J = N / k, j, i;
    bool zero = false;
    bin[0] = 1;
    for (j = 1; j <= J; j++) {
        if (zero || m < (seq_t)j) { zero = true; bin[j] = 0; continue; }
        {
            seq_t C = bin[j - 1];
            seq_t g = gcd(C, (seq_t)j);
            seq_t q = (seq_t)j / g;
            bin[j] = (C / g) * ((m - (seq_t)j + 1) / q);
        }
    }
    for (i = N; i >= k; i--) {
        seq_t s = 0;
        for (j = 1; j * k <= i; j++)
            if (bin[j] != 0) s += bin[j] * P[i - j * k];
        P[i] += s;
        if (i == k) break;
    }
}

static seq_t A7561_small_a(idx_t n)
{
    idx_t N, m;
    seq_t *B, *C, *bin, r;
    if (n == 0) return 0;
    N = n - 1;
    B = A7561_alloc_zero(N + 1);
    C = A7561_alloc_zero(N + 1);
    bin = A7561_alloc_zero(N + 2);
    B[0] = 1; C[0] = 1;
    for (m = 1; m <= N; m++) {
        seq_t am = C[m - 1];
        A7561_mulfac(B, N, m, am, bin);
        A7561_mulfac(C, N, m, B[m], bin);
    }
    r = C[N];
    A7561_release(B, N + 1); A7561_release(C, N + 1); A7561_release(bin, N + 2);
    return r;
}

static seq_t *A7561_A, *A7561_Bv, *A7561_Cv, *A7561_AP, *A7561_AN, *A7561_BP, *A7561_BN;
static idx_t A7561_cnt = 0, A7561_cap = 0;

static seq_t A007561_a(idx_t n)
{
    idx_t m;
    if (A7561_is_fixed_width() && n <= 200) return A7561_small_a(n);
    if (n == 0) return 0;
    if (n + 1 > A7561_cap) {
        idx_t nc = A7561_cap ? A7561_cap : 64;
        while (nc < n + 1) nc *= 2;
        A7561_A = A7561_grow_zero(A7561_A, A7561_cap, nc);
        A7561_Bv = A7561_grow_zero(A7561_Bv, A7561_cap, nc);
        A7561_Cv = A7561_grow_zero(A7561_Cv, A7561_cap, nc);
        A7561_AP = A7561_grow_zero(A7561_AP, A7561_cap, nc);
        A7561_AN = A7561_grow_zero(A7561_AN, A7561_cap, nc);
        A7561_BP = A7561_grow_zero(A7561_BP, A7561_cap, nc);
        A7561_BN = A7561_grow_zero(A7561_BN, A7561_cap, nc);
        A7561_cap = nc;
    }
    if (A7561_cnt == 0) {
        A7561_A[0] = 0; A7561_Bv[0] = 1; A7561_Cv[0] = 1;
        A7561_AP[0] = 0; A7561_AN[0] = 0; A7561_BP[0] = 0; A7561_BN[0] = 0;
        A7561_cnt = 1;
    }
    for (m = A7561_cnt; m <= n; m++) {
        A7561_A[m] = A7561_Cv[m - 1];
        A7561_ecomp(A7561_A, m, A7561_AP, A7561_AN);
        A7561_Bv[m] = A7561_wstep(A7561_Bv, A7561_AP, A7561_AN, m);
        A7561_ecomp(A7561_Bv, m, A7561_BP, A7561_BN);
        A7561_Cv[m] = A7561_wstep(A7561_Cv, A7561_BP, A7561_BN, m);
        A7561_cnt = m + 1;
    }
    return A7561_A[n];
}

seq_t a(idx_t n)
{
    idx_t k;
    seq_t *u, *P, *bin, *Ng, r;
    bool fixed = A7561_is_fixed_width();
    if (n == 0) return 1;
    if (fixed && n > 90) n = 90; /* values overflow long before this */
    u = A7561_alloc_zero(n + 1);
    P = A7561_alloc_zero(n + 1);
    for (k = 1; k <= n; k++) u[k] = A007561_a(k);
    if (fixed) {
        bin = A7561_alloc_zero(n + 2);
        P[0] = 1;
        for (k = 1; k <= n; k++) A7561_mulfac(P, n, k, u[k], bin);
        r = P[n];
        A7561_release(bin, n + 2);
    } else {
        seq_t *W = A7561_alloc_zero(n + 1);
        Ng = A7561_alloc_zero(n + 1);
        for (k = 1; k <= n; k++) A7561_ecomp(u, k, P, Ng);
        W[0] = 1;
        for (k = 1; k <= n; k++) W[k] = A7561_wstep(W, P, Ng, k);
        r = W[n];
        A7561_release(W, n + 1);
        A7561_release(Ng, n + 1);
    }
    A7561_release(u, n + 1);
    A7561_release(P, n + 1);
    return r;
}
