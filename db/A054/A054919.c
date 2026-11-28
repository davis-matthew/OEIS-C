/*
 * A054919  Number of nonisomorphic connected unlabeled binary relations on n
 *          nodes.
 * https://oeis.org/A054919
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (1/n) * Sum_{d|n} mu(n/d)*c(d), where c(k) = k*A000595(k)
 *            - Sum_{j=1..k-1} c(j)*A000595(k-j) (inverse Euler transform of
 *            A000595); a(0) = 1
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 12,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

static seq_t r595_mul(seq_t x, seq_t y) {
    return (seq_t)(1u * x * y);
}

static seq_t r595_inv(seq_t q) {
    seq_t x = q;
    for (int i = 0; i < 7; i++)
        x = r595_mul(x, (seq_t)(2 - r595_mul(q, x)));
    return x;
}

static int r595_wcache = 0;

static int r595_width(void) {
    if (r595_wcache == 0) {
        seq_t x = 1;
        int k = 0, w = -1;
        while (k < 1100) {
            x = (seq_t)(x << 1);
            k++;
            if (x == 0) { w = k; break; }
        }
        r595_wcache = w;
    }
    return r595_wcache;
}

typedef struct {
    idx_t *p;
    idx_t *s;
    int depth;
    int w;
    seq_t *sum;
} r595_ctx;

static void r595_big(r595_ctx *c, idx_t rem, idx_t maxp, uint64_t e, seq_t C) {
    if (rem == 0) {
        *c->sum += C << e;
        return;
    }
    idx_t top = maxp < rem ? maxp : rem;
    for (idx_t j = top; j >= 1; j--) {
        uint64_t g = 0;
        for (int d = 0; d < c->depth; d++)
            g += gcd_u64(c->p[d], j) * c->s[d];
        seq_t Cj = C;
        for (idx_t s = 1; s * j <= rem; s++) {
            Cj /= j;
            Cj /= s;
            uint64_t ej = e + s * s * j + 2 * s * g;
            c->p[c->depth] = j;
            c->s[c->depth] = s;
            c->depth++;
            r595_big(c, rem - s * j, j - 1, ej, Cj);
            c->depth--;
        }
    }
}

static void r595_fix(r595_ctx *c, idx_t rem, idx_t maxp, uint64_t e,
                     uint64_t t, seq_t m) {
    if (rem == 0) {
        uint64_t k = e - t;
        if (k < (uint64_t)c->w) {
            seq_t term = (seq_t)((seq_t)1 << k);
            *c->sum += r595_mul(term, r595_inv(m));
        }
        return;
    }
    idx_t top = maxp < rem ? maxp : rem;
    for (idx_t j = top; j >= 1; j--) {
        uint64_t g = 0;
        for (int d = 0; d < c->depth; d++)
            g += gcd_u64(c->p[d], j) * c->s[d];
        uint64_t jo = j, jt = 0;
        while ((jo & 1) == 0) { jo >>= 1; jt++; }
        seq_t mj = m;
        uint64_t tj = t;
        for (idx_t s = 1; s * j <= rem; s++) {
            uint64_t so = s, st = 0;
            while ((so & 1) == 0) { so >>= 1; st++; }
            mj = r595_mul(mj, (seq_t)jo);
            mj = r595_mul(mj, (seq_t)so);
            tj += jt + st;
            uint64_t ej = e + s * s * j + 2 * s * g;
            c->p[c->depth] = j;
            c->s[c->depth] = s;
            c->depth++;
            r595_fix(c, rem - s * j, j - 1, ej, tj, mj);
            c->depth--;
        }
    }
}

static seq_t A000595_a(idx_t n) {
    int w = r595_width();
    seq_t sum = 0;
    r595_ctx c;
    c.p = (idx_t *)malloc((n + 1) * sizeof(idx_t));
    c.s = (idx_t *)malloc((n + 1) * sizeof(idx_t));
    c.depth = 0;
    c.w = w;
    c.sum = &sum;
    seq_t result;
    if (w < 0) {
        seq_t f = 1;
        for (idx_t i = 2; i <= n; i++) f *= i;
        r595_big(&c, n, n, 0, f);
        result = sum / f;
    } else {
        r595_fix(&c, n, n, 0, 0, (seq_t)1);
        result = sum;
    }
    free(c.p);
    free(c.s);
    return result;
}

static int a054919_mu(idx_t m) {
    int r = 1;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    seq_t *b = mem_new(seq_t, n + 1);
    seq_t *c = mem_new(seq_t, n + 1);
    for (idx_t k = 1; k <= n; k++) b[k] = A000595_a(k);
    for (idx_t k = 1; k <= n; k++) {
        seq_t v = (seq_t)k * b[k];
        for (idx_t j = 1; j < k; j++) v -= c[j] * b[k - j];
        c[k] = v;
    }
    seq_t S = 0;
    for (idx_t d = 1; d <= n; d++) {
        if (n % d != 0) continue;
        int mu = a054919_mu(n / d);
        if (mu == 1) S += c[d];
        else if (mu == -1) S -= c[d];
    }
    seq_t res;
    int w = r595_width();
    if (w > 0 && (n & 1)) res = r595_mul(S, r595_inv((seq_t)n));
    else res = S / (seq_t)n;
    mem_free(b);
    mem_free(c);
    return res;
}
