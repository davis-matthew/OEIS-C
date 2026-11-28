/*
 * A399664  Triangle read by rows: T(n, k) is the number of mapping patterns
 *          of order n with largest component size <= k.
 * https://oeis.org/A399664
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (1/n) * Sum_{q=1..n} T(n-q,k) * Sum_{d|q, d<=k}
 *            d*A002861(d), T(0,k)=1, T(n,0)=0 for n>0; triangle flattened by
 *            rows, a(n(n+1)/2 + k) = T(n,k)
 * Range:     u8 n <= 24, u16 n <= 64, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/totient_u64.h"
#include "../utils/mem.h"

static seq_t *a001028_z(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *a001028_grow(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = a001028_z(newlen);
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
            a2861_br = a001028_z(nc);
            a2861_bs = a001028_z(nc);
            a2861_bc = a001028_z(nc);
        } else {
            a2861_br = a001028_grow(a2861_br, a2861_bcap, nc);
            a2861_bs = a001028_grow(a2861_bs, a2861_bcap, nc);
            a2861_bc = a001028_grow(a2861_bc, a2861_bcap, nc);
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

seq_t a(idx_t m)
{
    idx_t n = 0, k, i, q, d, lim;
    while ((n + 1) * (n + 2) / 2 <= m) n++;
    k = m - n * (n + 1) / 2;
    if (n == 0) return 1;
    if (k == 0) return 0;
    seq_t *s = mem_new(seq_t, (size_t)(n + 1));
    seq_t *T = mem_new(seq_t, (size_t)(n + 1));
    lim = k < n ? k : n;
    for (d = 1; d <= lim; d++) {
        seq_t w = (seq_t)d * A002861_a(d);
        for (q = d; q <= n; q += d) s[q] += w;
    }
    T[0] = 1;
    for (i = 1; i <= n; i++) {
        seq_t acc = 0;
        for (q = 1; q <= i; q++) acc += T[i - q] * s[q];
        T[i] = acc / (seq_t)i;
    }
    seq_t r = T[n];
    mem_free(s);
    mem_free(T);
    return r;
}
