/*
 * A361664  a(n) = A074206(A361662(n))/n.
 * https://oeis.org/A361664
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A074206(A361662(n))/n; k = A361662(n) is found by the
 *            prime-signature search (least A025487 number k with n |
 *            A074206(k)), then A074206(k) = Sum_{j>=1} Sum_{i=0..j}
 *            (-1)^(j-i) C(j,i) Prod_t C(e_t+i-1,e_t) is evaluated exactly in
 *            multi-precision and divided by n
 * Range:     u8 n <= 26, u16 n <= 86, u32 n <= 316, u64 n <= 3308,
 *            u128 n <= 7732, big n <= 7420
 * Validated: full, timeout, 7420 terms through n = 7420 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef unsigned __int128 S_u128;

static uint64_t S_n;
static uint64_t *S_tab;
static size_t S_N;
static uint64_t S_pr[400];
static int S_np = 0;
static int S_ex[400];
static int S_bex[400];
static int S_bd;
static S_u128 S_L;
static S_u128 S_best;
static bool S_have;

static void S_init_primes(void)
{
    if (S_np) return;
    uint64_t c = 2;
    while (S_np < 400) {
        bool ok = true;
        for (int i = 0; i < S_np && S_pr[i] * S_pr[i] <= c; i++)
            if (c % S_pr[i] == 0) { ok = false; break; }
        if (ok) S_pr[S_np++] = c;
        c++;
    }
}

static uint64_t S_C(size_t x, size_t y)
{
    return S_tab[x * (S_N + 1) + y];
}

static bool S_eval(int d)
{
    uint64_t n = S_n;
    int om = 0;
    for (int t = 0; t < d; t++) om += S_ex[t];
    if (om == 0) return (1 % n) == 0;
    uint64_t *P = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(om + 1));
    for (int i = 0; i <= om; i++) {
        S_u128 pr = 1 % n;
        for (int t = 0; t < d; t++) {
            int e = S_ex[t];
            size_t x = (size_t)(e + i - 1);
            if (i == 0) { pr = 0; break; }
            pr = (pr * S_C(x, (size_t)e)) % n;
        }
        P[i] = (uint64_t)pr;
    }
    uint64_t total = 0;
    for (int j = 1; j <= om; j++) {
        uint64_t g = 0;
        for (int i = 0; i <= j; i++) {
            uint64_t term = (uint64_t)(((S_u128)S_C((size_t)j, (size_t)i) * P[i]) % n);
            if (((j - i) & 1) == 0) g = (uint64_t)(((S_u128)g + term) % n);
            else g = (uint64_t)(((S_u128)g + n - term) % n);
        }
        total = (uint64_t)(((S_u128)total + g) % n);
    }
    free(P);
    return total == 0;
}

static void S_dfs(int d, S_u128 k, int maxe)
{
    if (S_have && k >= S_best) return;
    if (S_eval(d)) {
        if (!S_have || k < S_best) {
            S_best = k; S_have = true;
            S_bd = d;
            for (int t = 0; t < d; t++) S_bex[t] = S_ex[t];
        }
        return;
    }
    if (d >= 399) return;
    S_u128 p = (S_u128)S_pr[d];
    S_u128 kk = k;
    for (int e = 1; e <= maxe; e++) {
        if (kk > S_L / p) break;
        kk = kk * p;
        if (S_have && kk >= S_best) break;
        S_ex[d] = e;
        S_dfs(d + 1, kk, e);
    }
}

static bool S_search(uint64_t n)
{
    S_init_primes();
    S_n = n;
    S_u128 L = 64;
    for (;;) {
        int bits = 0;
        S_u128 t = L;
        while (t > 0) { t >>= 1; bits++; }
        size_t N = (size_t)(2 * bits + 4);
        S_N = N;
        S_tab = (uint64_t *)malloc(sizeof(uint64_t) * (N + 1) * (N + 1));
        for (size_t x = 0; x <= N; x++) {
            for (size_t y = 0; y <= N; y++) {
                uint64_t v;
                if (y == 0) v = 1 % S_n;
                else if (x == 0) v = 0;
                else v = (uint64_t)(((S_u128)S_tab[(x - 1) * (N + 1) + y - 1]
                                     + (y <= x - 1 ? S_tab[(x - 1) * (N + 1) + y] : 0)) % S_n);
                S_tab[x * (N + 1) + y] = v;
            }
        }
        S_L = L;
        S_have = false;
        S_best = 0;
        S_bd = 0;
        S_dfs(0, (S_u128)1, 1000);
        free(S_tab);
        S_tab = NULL;
        if (S_have) return true;
        S_u128 nl = L * 4;
        if (nl <= L) return false;
        L = nl;
    }
}

/* ---- small fixed-size multi-precision naturals (32-bit limbs) ---- */
#define S_NL 96
typedef struct { int len; uint32_t d[S_NL]; } S_bn;

static void S_bn_set(S_bn *x, uint32_t v)
{
    x->len = v ? 1 : 0;
    x->d[0] = v;
}

static void S_bn_mul_small(S_bn *x, uint32_t m)
{
    uint64_t carry = 0;
    for (int i = 0; i < x->len; i++) {
        uint64_t v = (uint64_t)x->d[i] * m + carry;
        x->d[i] = (uint32_t)v;
        carry = v >> 32;
    }
    if (carry && x->len < S_NL) x->d[x->len++] = (uint32_t)carry;
    while (x->len > 0 && x->d[x->len - 1] == 0) x->len--;
}

static uint64_t S_bn_div_small(S_bn *x, uint64_t m)
{
    S_u128 rem = 0;
    for (int i = x->len - 1; i >= 0; i--) {
        S_u128 cur = (rem << 32) | x->d[i];
        x->d[i] = (uint32_t)(cur / m);
        rem = cur % m;
    }
    while (x->len > 0 && x->d[x->len - 1] == 0) x->len--;
    return (uint64_t)rem;
}

static void S_bn_add(S_bn *x, const S_bn *y)
{
    int n = x->len > y->len ? x->len : y->len;
    uint64_t carry = 0;
    for (int i = 0; i < n; i++) {
        uint64_t v = carry;
        if (i < x->len) v += x->d[i];
        if (i < y->len) v += y->d[i];
        x->d[i] = (uint32_t)v;
        carry = v >> 32;
    }
    x->len = n;
    if (carry && x->len < S_NL) x->d[x->len++] = (uint32_t)carry;
}

static void S_bn_sub(S_bn *x, const S_bn *y) /* requires x >= y */
{
    int64_t borrow = 0;
    for (int i = 0; i < x->len; i++) {
        int64_t v = (int64_t)x->d[i] - borrow - (i < y->len ? (int64_t)y->d[i] : 0);
        if (v < 0) { v += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        x->d[i] = (uint32_t)v;
    }
    while (x->len > 0 && x->d[x->len - 1] == 0) x->len--;
}

static void S_bn_mul(S_bn *r, const S_bn *x, const S_bn *y)
{
    int n = x->len + y->len;
    if (n > S_NL) n = S_NL;
    for (int i = 0; i < n; i++) r->d[i] = 0;
    for (int i = 0; i < x->len; i++) {
        uint64_t carry = 0;
        for (int j = 0; j < y->len && i + j < S_NL; j++) {
            uint64_t v = (uint64_t)x->d[i] * y->d[j] + r->d[i + j] + carry;
            r->d[i + j] = (uint32_t)v;
            carry = v >> 32;
        }
        int k = i + y->len;
        while (carry && k < S_NL) {
            uint64_t v = (uint64_t)r->d[k] + carry;
            r->d[k] = (uint32_t)v;
            carry = v >> 32;
            k++;
        }
    }
    r->len = n;
    while (r->len > 0 && r->d[r->len - 1] == 0) r->len--;
}

/* A074206(k)/n for the signature of k, exactly */
static seq_t S_H_div(const int *ex, int d, uint64_t n)
{
    int om = 0;
    for (int t = 0; t < d; t++) om += ex[t];
    S_bn pos, neg, c, term;
    if (om == 0) {
        S_bn_set(&pos, 1);
    } else {
        S_bn *P = (S_bn *)malloc(sizeof(S_bn) * (size_t)(om + 1));
        S_bn_set(&P[0], 0);
        for (int i = 1; i <= om; i++) {
            S_bn_set(&P[i], 1);
            for (int t = 0; t < d; t++)
                for (int m = 1; m <= ex[t]; m++) {
                    S_bn_mul_small(&P[i], (uint32_t)(i - 1 + m));
                    S_bn_div_small(&P[i], (uint64_t)m);
                }
        }
        S_bn_set(&pos, 0);
        S_bn_set(&neg, 0);
        for (int i = 1; i <= om; i++) {
            S_bn_set(&c, 1); /* C(j,i) starting at j=i */
            for (int j = i; j <= om; j++) {
                if (j >= 1) {
                    S_bn_mul(&term, &c, &P[i]);
                    if (((j - i) & 1) == 0) S_bn_add(&pos, &term);
                    else S_bn_add(&neg, &term);
                }
                S_bn_mul_small(&c, (uint32_t)(j + 1));
                S_bn_div_small(&c, (uint64_t)(j + 1 - i));
            }
        }
        free(P);
        S_bn_sub(&pos, &neg);
    }
    S_bn_div_small(&pos, n);
    seq_t r = (seq_t)0;
    for (int i = pos.len - 1; i >= 0; i--) {
        for (int b = 3; b >= 0; b--) {
            r = r * (seq_t)256;
            r = r + (seq_t)((pos.d[i] >> (8 * b)) & 0xFFu);
        }
    }
    return r;
}

seq_t a(idx_t n)
{
    if (!S_search((uint64_t)n)) return (seq_t)0;
    return S_H_div(S_bex, S_bd, (uint64_t)n);
}
