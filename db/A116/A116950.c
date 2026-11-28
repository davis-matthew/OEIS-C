/*
 * A116950  Number of functional patterns on n elements; or digraphs with
 *          maximum outdegree 1, n arrows and every point connected to an
 *          arrow.
 * https://oeis.org/A116950
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nice, nonn
 * Formula:   a(n) = [x^n] Product_{k>=1} (1-x^k)^(-b(k)), the Euler transform
 *            of b(k) = A002861(k) + A000081(k+1), a(0) = 1. Big build: a(n) =
 *            (1/n)*Sum_{k=1..n} c(k)*a(n-k), c(k) = Sum_{d|k} d*b(d).
 *            Fixed-width build: the same product, expanded by multichoose
 *            with no division of overflowed values
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 20, u64 n <= 41, u128 n <= 82,
 *            big any n
 * Validated: full, pass, 2128 terms through n = 2127 (2026-11-26)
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

typedef unsigned __int128 e116_u128;

static int e116_is_fixed(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 300; i++) {
        x = x + x;
        if (x == 0) return 1;
    }
    return 0;
}

static seq_t *e116_z(idx_t len)
{
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *e116_grow(seq_t *old, idx_t oldlen, idx_t newlen)
{
    seq_t *p = e116_z(newlen);
    for (idx_t i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

/* exact division S/n modulo 2^128 */
static e116_u128 e116_exdiv(e116_u128 S, idx_t n)
{
    int v = 0, i;
    idx_t o = n;
    e116_u128 inv, q;
    while ((o & 1) == 0) { o >>= 1; v++; }
    inv = (e116_u128)o;
    for (i = 0; i < 8; i++) inv *= (e116_u128)2 - (e116_u128)o * inv;
    q = (S >> v) * inv;
    if (v > 0) q &= (((e116_u128)1) << (128 - v)) - 1;
    return q;
}

/* ---------- fixed-width state (rooted trees r, connected-function helper c) ---------- */
static e116_u128 *e116_fr = NULL, *e116_fs = NULL, *e116_fc = NULL;
static idx_t e116_fN = 0, e116_fcap = 0;

static void e116_fixed_ensure(idx_t n)
{
    idx_t m, k, d;
    if (n + 1 > e116_fcap) {
        idx_t nc = (n + 1) * 2;
        e116_fr = (e116_u128 *)realloc(e116_fr, nc * sizeof(e116_u128));
        e116_fs = (e116_u128 *)realloc(e116_fs, nc * sizeof(e116_u128));
        e116_fc = (e116_u128 *)realloc(e116_fc, nc * sizeof(e116_u128));
        e116_fcap = nc;
    }
    for (m = e116_fN + 1; m <= n; m++) {
        e116_u128 S, t;
        if (m == 1) {
            e116_fr[1] = 1;
        } else {
            S = 0;
            for (k = 1; k < m; k++) S += e116_fs[k] * e116_fr[m - k];
            e116_fr[m] = e116_exdiv(S, m - 1);
        }
        t = 0;
        for (d = 1; d * d <= m; d++) {
            if (m % d == 0) {
                t += (e116_u128)d * e116_fr[d];
                if (d != m / d) t += (e116_u128)(m / d) * e116_fr[m / d];
            }
        }
        e116_fs[m] = t;
        S = (e116_u128)m * e116_fr[m];
        for (k = 1; k < m; k++) S += e116_fr[k] * e116_fc[m - k];
        e116_fc[m] = S;
    }
    if (n > e116_fN) e116_fN = n;
}

/* ---------- big state ---------- */
static seq_t *e116_br = NULL, *e116_bs = NULL, *e116_bc = NULL;
static seq_t *e116_b = NULL, *e116_ec = NULL, *e116_ea = NULL;
static idx_t e116_bN = 0, e116_bcap = 0;   /* r/c computed through bN */
static idx_t e116_eN = 0;                  /* b, ec, ea computed through eN */

static void e116_big_ensure(idx_t n)
{
    idx_t m, k, d;
    idx_t need = n + 2;
    if (need > e116_bcap) {
        idx_t nc = need * 2;
        if (e116_bcap == 0) {
            e116_br = e116_z(nc); e116_bs = e116_z(nc); e116_bc = e116_z(nc);
            e116_b = e116_z(nc); e116_ec = e116_z(nc); e116_ea = e116_z(nc);
            e116_ea[0] = 1;
        } else {
            e116_br = e116_grow(e116_br, e116_bcap, nc);
            e116_bs = e116_grow(e116_bs, e116_bcap, nc);
            e116_bc = e116_grow(e116_bc, e116_bcap, nc);
            e116_b = e116_grow(e116_b, e116_bcap, nc);
            e116_ec = e116_grow(e116_ec, e116_bcap, nc);
            e116_ea = e116_grow(e116_ea, e116_bcap, nc);
        }
        e116_bcap = nc;
    }
    for (m = e116_bN + 1; m <= n + 1; m++) {
        seq_t S, t;
        if (m == 1) {
            e116_br[1] = 1;
        } else {
            S = 0;
            for (k = 1; k < m; k++) S += e116_bs[k] * e116_br[m - k];
            e116_br[m] = S / (seq_t)(m - 1);
        }
        t = 0;
        for (d = 1; d * d <= m; d++) {
            if (m % d == 0) {
                t += (seq_t)d * e116_br[d];
                if (d != m / d) t += (seq_t)(m / d) * e116_br[m / d];
            }
        }
        e116_bs[m] = t;
        S = (seq_t)m * e116_br[m];
        for (k = 1; k < m; k++) S += e116_br[k] * e116_bc[m - k];
        e116_bc[m] = S;
    }
    if (n + 1 > e116_bN) e116_bN = n + 1;
    for (m = e116_eN + 1; m <= n; m++) {
        seq_t S = 0, t = 0;
        for (d = 1; d <= m; d++)
            if (m % d == 0) S += (seq_t)totient_u64(m / d) * e116_bc[d];
        e116_b[m] = S / (seq_t)m + e116_br[m + 1];
        for (d = 1; d <= m; d++)
            if (m % d == 0) t += (seq_t)d * e116_b[d];
        e116_ec[m] = t;
        S = 0;
        for (k = 1; k <= m; k++) S += e116_ec[k] * e116_ea[m - k];
        e116_ea[m] = S / (seq_t)m;
    }
    if (n > e116_eN) e116_eN = n;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if (!e116_is_fixed()) {
        e116_big_ensure(n);
        return e116_ea[n];
    } else {
        idx_t k, m, j, d;
        seq_t *P, *M, *B;
        seq_t res;
        if (n > 200) return 0;
        e116_fixed_ensure(n + 1);
        P = e116_z(n + 2);
        M = e116_z(n + 2);
        B = e116_z(n + 2);
        for (k = 1; k <= n; k++) {
            e116_u128 S = 0;
            for (d = 1; d <= k; d++)
                if (k % d == 0) S += (e116_u128)totient_u64(k / d) * e116_fc[d];
            B[k] = (seq_t)e116_exdiv(S, k) + (seq_t)e116_fr[k + 1];
        }
        P[0] = 1;
        for (k = 1; k <= n; k++) {
            seq_t c = B[k];
            idx_t J = n / k;
            M[0] = 1;
            for (j = 1; j <= J; j++) {
                unsigned long long r = (unsigned long long)(M[j - 1] % (seq_t)j);
                unsigned long long g = gcd_u64(r, (unsigned long long)j);
                seq_t x = M[j - 1] / (seq_t)g;
                seq_t y = (c + (seq_t)(j - 1)) / (seq_t)((unsigned long long)j / g);
                M[j] = x * y;
            }
            for (m = n; m >= k; m--) {
                seq_t sum = P[m];
                idx_t r = m - k;
                for (j = 1;; j++) {
                    sum += M[j] * P[r];
                    if (r < k) break;
                    r -= k;
                }
                P[m] = sum;
            }
        }
        res = P[n];
        mem_free(P); mem_free(M); mem_free(B);
        return res;
    }
}
