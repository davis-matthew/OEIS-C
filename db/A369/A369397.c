/*
 * A369397  Number of binary relations R on [n] such that the (unique)
 *          idempotent in {R,R^2,R^3,...} is an equivalence relation.
 * https://oeis.org/A369397
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   E.g.f.: exp(s(2x)-x), s(x) = e.g.f. of A003030. So b(0)=1, b(n)
 *            = Sum_{k=1..n} binomial(n-1,k-1)*g(k)*b(n-k), with g(1)=1 and
 *            g(k)=2^k*A003030(k) for k>=2
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 8, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/binomial.h"

static seq_t *A003030_grow(seq_t *old, idx_t oldlen, idx_t newlen)
{
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    idx_t i;
    for (i = 0; i < newlen; i++) p[i] = 0;
    for (i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

static seq_t a3030_two_pow(idx_t e) {
    seq_t r = 1;
    seq_t b = 2;
    while (e) {
        if (e & 1) r = r * b;
        e >>= 1;
        if (e) b = b * b;
    }
    return r;
}

static seq_t *a3030_c = NULL;
static seq_t *a3030_s = NULL;
static seq_t *a3030_row = NULL;
static idx_t a3030_done = 0;
static idx_t a3030_cap = 0;

static void a3030_ensure(idx_t n) {
    if (n + 2 <= a3030_cap) return;
    idx_t nc = a3030_cap ? a3030_cap : 16;
    while (nc < n + 2) nc *= 2;
    a3030_c = A003030_grow(a3030_c, a3030_cap, nc);
    a3030_s = A003030_grow(a3030_s, a3030_cap, nc);
    a3030_row = A003030_grow(a3030_row, a3030_cap, nc);
    if (a3030_cap == 0) {
        a3030_row[0] = 1;
        a3030_c[0] = 0;
        a3030_s[0] = 0;
    }
    a3030_cap = nc;
}

static seq_t A003030_a(idx_t n) {
    if (n == 0) return 0;
    a3030_ensure(n);
    while (a3030_done < n) {
        idx_t m = a3030_done + 1;
        idx_t k;
        seq_t sum_s = 0;
        for (k = 1; k < m; k++)
            sum_s += a3030_row[k - 1] * a3030_s[k] * a3030_c[m - k];
        a3030_row[m] = 1;
        for (k = m - 1; k >= 1; k--)
            a3030_row[k] += a3030_row[k - 1];
        seq_t sub = 0;
        for (k = 1; k < m; k++) {
            idx_t r = m - k;
            sub += a3030_row[k] * a3030_c[k] * a3030_two_pow(k * r + r * (r - 1));
        }
        seq_t cm = a3030_two_pow(m * (m - 1)) - sub;
        a3030_c[m] = cm;
        a3030_s[m] = cm + sum_s;
        a3030_done = m;
    }
    return a3030_s[n];
}

seq_t a(idx_t n) {
    idx_t i, k;
    seq_t *g = mem_new(seq_t, (size_t)n + 2);
    seq_t *b = mem_new(seq_t, (size_t)n + 2);
    seq_t *row = mem_new(seq_t, (size_t)n + 2); /* binomial(i-1, .) */
    seq_t res;
    g[1] = 1;
    for (k = 2; k <= n; k++) g[k] = a3030_two_pow(k) * A003030_a(k);
    b[0] = 1;
    row[0] = 1;
    for (i = 1; i <= n; i++) {
        /* row holds binomial(i-1, 0..i-1) */
        seq_t sum = 0;
        for (k = 1; k <= i; k++)
            sum += row[k - 1] * g[k] * b[i - k];
        b[i] = sum;
        /* advance row to binomial(i, .) */
        row[i] = 1;
        for (k = i - 1; k >= 1; k--)
            row[k] += row[k - 1];
    }
    res = b[n];
    mem_free(g);
    mem_free(b);
    mem_free(row);
    return res;
}
