/*
 * A124682  a(n) = A002861(n) + A000081(n).
 * https://oeis.org/A124682
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002861(n) + A000081(n), where A002861(n) =
 *            (1/n)*Sum_{d|n} phi(n/d)*c(d) (c from the CIK transform of
 *            A000081) and A000081 is the Euler-transform fixed point a(n+1) =
 *            [x^n] Product_{k>=1} (1-x^k)^(-a(k)), a(1) = 1
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 23, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   gcd_u64, mem, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/totient_u64.h"
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

/* ---------------- A002861 ---------------- */

static seq_t *A124682_z(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A124682_grow(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = A124682_z(newlen);
    for (idx_t i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

static int a2861_is_fixed(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 300; i++) {
        x = x + x;
        if (x == 0) return 1;
    }
    return 0;
}

typedef unsigned __int128 a2861_u128;

static a2861_u128 a2861_exdiv(a2861_u128 S, idx_t n)
{
    int v = 0, i;
    idx_t o = n;
    a2861_u128 inv, q;
    while ((o & 1) == 0) { o >>= 1; v++; }
    inv = (a2861_u128)o;
    for (i = 0; i < 8; i++) inv *= (a2861_u128)2 - (a2861_u128)o * inv;
    q = (S >> v) * inv;
    if (v > 0) q &= (((a2861_u128)1) << (128 - v)) - 1;
    return q;
}

static a2861_u128 *a2861_fr = NULL, *a2861_fs = NULL, *a2861_fc = NULL;
static idx_t a2861_fN = 0, a2861_fcap = 0;

static void a2861_fixed_ensure(idx_t n)
{
    idx_t m, k, d;
    if (n + 1 > a2861_fcap) {
        idx_t nc = (n + 1) * 2;
        a2861_fr = (a2861_u128 *)realloc(a2861_fr, nc * sizeof(a2861_u128));
        a2861_fs = (a2861_u128 *)realloc(a2861_fs, nc * sizeof(a2861_u128));
        a2861_fc = (a2861_u128 *)realloc(a2861_fc, nc * sizeof(a2861_u128));
        a2861_fcap = nc;
    }
    for (m = a2861_fN + 1; m <= n; m++) {
        a2861_u128 S, t;
        if (m == 1) {
            a2861_fr[1] = 1;
        } else {
            S = 0;
            for (k = 1; k < m; k++) S += a2861_fs[k] * a2861_fr[m - k];
            a2861_fr[m] = a2861_exdiv(S, m - 1);
        }
        t = 0;
        for (d = 1; d * d <= m; d++) {
            if (m % d == 0) {
                t += (a2861_u128)d * a2861_fr[d];
                if (d != m / d) t += (a2861_u128)(m / d) * a2861_fr[m / d];
            }
        }
        a2861_fs[m] = t;
        S = (a2861_u128)m * a2861_fr[m];
        for (k = 1; k < m; k++) S += a2861_fr[k] * a2861_fc[m - k];
        a2861_fc[m] = S;
    }
    if (n > a2861_fN) a2861_fN = n;
}

static seq_t *a2861_br = NULL, *a2861_bs = NULL, *a2861_bc = NULL;
static idx_t a2861_bN = 0, a2861_bcap = 0;

static void a2861_big_ensure(idx_t n)
{
    idx_t m, k, d;
    if (n + 1 > a2861_bcap) {
        idx_t nc = (n + 1) * 2;
        if (a2861_bcap == 0) {
            a2861_br = A124682_z(nc);
            a2861_bs = A124682_z(nc);
            a2861_bc = A124682_z(nc);
        } else {
            a2861_br = A124682_grow(a2861_br, a2861_bcap, nc);
            a2861_bs = A124682_grow(a2861_bs, a2861_bcap, nc);
            a2861_bc = A124682_grow(a2861_bc, a2861_bcap, nc);
        }
        a2861_bcap = nc;
    }
    for (m = a2861_bN + 1; m <= n; m++) {
        seq_t S, t;
        if (m == 1) {
            a2861_br[1] = 1;
        } else {
            S = 0;
            for (k = 1; k < m; k++) S += a2861_bs[k] * a2861_br[m - k];
            a2861_br[m] = S / (seq_t)(m - 1);
        }
        t = 0;
        for (d = 1; d * d <= m; d++) {
            if (m % d == 0) {
                t += (seq_t)d * a2861_br[d];
                if (d != m / d) t += (seq_t)(m / d) * a2861_br[m / d];
            }
        }
        a2861_bs[m] = t;
        S = (seq_t)m * a2861_br[m];
        for (k = 1; k < m; k++) S += a2861_br[k] * a2861_bc[m - k];
        a2861_bc[m] = S;
    }
    if (n > a2861_bN) a2861_bN = n;
}

static seq_t A002861_a(idx_t n)
{
    idx_t d;
    if (n == 0) return 0;
    if (a2861_is_fixed()) {
        a2861_u128 S = 0;
        a2861_fixed_ensure(n);
        for (d = 1; d <= n; d++)
            if (n % d == 0) S += (a2861_u128)totient_u64(n / d) * a2861_fc[d];
        return (seq_t)a2861_exdiv(S, n);
    } else {
        seq_t S = 0;
        a2861_big_ensure(n);
        for (d = 1; d <= n; d++)
            if (n % d == 0) S += (seq_t)totient_u64(n / d) * a2861_bc[d];
        return S / (seq_t)n;
    }
}

/* ---------------- A000081 ---------------- */

#define A81_MAX 32768

static seq_t A81_T[A81_MAX + 2];
static seq_t A81_P[A81_MAX + 2];
static seq_t A81_M[A81_MAX + 2];
static idx_t A81_cap = 0;

static void a81_build(idx_t N)
{
    idx_t L = N;
    seq_t *P = A81_P;
    seq_t *M = A81_M;
    seq_t *T = A81_T;
    idx_t i, k, m, j;

    for (i = 0; i <= L; i++) { P[i] = 0; M[i] = 0; }
    for (i = 0; i <= N + 1; i++) T[i] = 0;
    P[0] = 1;
    T[0] = 0;
    T[1] = 1;

    for (k = 1; k < N; k++) {
        seq_t c = T[k];
        idx_t J = (L - 1) / k;
        M[0] = 1;
        for (j = 1; j <= J; j++) {
            unsigned long long r = (unsigned long long)(M[j - 1] % (seq_t)j);
            unsigned long long g = gcd_u64(r, (unsigned long long)j);
            seq_t x = M[j - 1] / (seq_t)g;
            seq_t y = (c + (seq_t)(j - 1)) / (seq_t)((unsigned long long)j / g);
            M[j] = x * y;
        }
        for (m = L - 1; m >= k; m--) {
            seq_t sum = P[m];
            idx_t r = m - k;
            for (j = 1;; j++) {
                sum += M[j] * P[r];
                if (r < k) break;
                r -= k;
            }
            P[m] = sum;
        }
        T[k + 1] = P[k];
    }
}

static seq_t A000081_a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A81_MAX) n = A81_MAX;
    if (n > A81_cap) {
        idx_t nc = A81_cap + A81_cap / 2;
        if (nc < n) nc = n;
        if (nc < 16) nc = 16;
        if (nc > A81_MAX) nc = A81_MAX;
        a81_build(nc);
        A81_cap = nc;
    }
    return A81_T[n];
}

seq_t a(idx_t n)
{
    return A002861_a(n) + A000081_a(n);
}
