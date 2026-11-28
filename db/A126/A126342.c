/*
 * A126342  Denominators of the limit of coefficients of q in { [x^n] W(x,q) }
 *          when read backward from [q^(n*(n-1)/2)] to [q^(n*(n-1)/2 -
 *          (n-1))], where W satisfies: W(x,q) = exp( q*x*W(q*x,q) ).
 * https://oeis.org/A126342
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  frac, nonn
 * Formula:   a(n) = denominator of c(n), where c(k) = lim_{N->oo} A126265(N,
 *            N*(N-1)/2 - k)/N! (the k-th coefficient read backward from the
 *            top degree). Computed from h_N(d) = Sum_{j=0..N-1} ((N-j)/N) *
 *            h_{N-j-1}(d1) * h_j(d2), d = (N-j)*j + d1 + d2, h_0 = 1; c(k) =
 *            h_{k+2}(k)
 * Range:     u8 n <= 5, u16 n <= 14, u32 n <= 35, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

typedef struct { seq_t n; seq_t d; } A126342_fr;

static A126342_fr A126342_make(seq_t n, seq_t d)
{
    A126342_fr r;
    if (n == 0) { r.n = 0; r.d = 1; return r; }
    seq_t g = gcd(n, d);
    r.n = n / g;
    r.d = d / g;
    return r;
}

static A126342_fr A126342_mul(A126342_fr x, A126342_fr y)
{
    A126342_fr r;
    if (x.n == 0 || y.n == 0) { r.n = 0; r.d = 1; return r; }
    seq_t g1 = gcd(x.n, y.d);
    seq_t g2 = gcd(y.n, x.d);
    r.n = (x.n / g1) * (y.n / g2);
    r.d = (x.d / g2) * (y.d / g1);
    return r;
}

static A126342_fr A126342_add(A126342_fr x, A126342_fr y)
{
    if (x.n == 0) return y;
    if (y.n == 0) return x;
    seq_t g = gcd(x.d, y.d);
    seq_t xd = x.d / g;
    seq_t num = x.n * (y.d / g) + y.n * xd;
    seq_t den = xd * y.d;
    return A126342_make(num, den);
}

static seq_t *A126342_cache = NULL;
static size_t A126342_K = 0;
static bool A126342_have = false;

static void A126342_build(size_t K)
{
    size_t N = K + 2;
    size_t W = K + 1;
    seq_t *hn = mem_new(seq_t, (N + 1) * W);
    seq_t *hd = mem_new(seq_t, (N + 1) * W);
    for (size_t i = 0; i < (N + 1) * W; ++i) { hn[i] = 0; hd[i] = 1; }
    hn[0] = 1;
    for (size_t n = 1; n <= N; ++n) {
        for (size_t j = 0; j < n; ++j) {
            size_t m = n - j;
            size_t s = m * j;
            if (s > K) continue;
            A126342_fr f = A126342_make((seq_t)m, (seq_t)n);
            for (size_t d1 = 0; d1 + s <= K; ++d1) {
                size_t ia = (m - 1) * W + d1;
                if (hn[ia] == 0) continue;
                A126342_fr a; a.n = hn[ia]; a.d = hd[ia];
                A126342_fr fa = A126342_mul(f, a);
                for (size_t d2 = 0; d1 + d2 + s <= K; ++d2) {
                    size_t ib = j * W + d2;
                    if (hn[ib] == 0) continue;
                    A126342_fr b; b.n = hn[ib]; b.d = hd[ib];
                    A126342_fr t = A126342_mul(fa, b);
                    size_t io = n * W + s + d1 + d2;
                    A126342_fr cur; cur.n = hn[io]; cur.d = hd[io];
                    cur = A126342_add(cur, t);
                    hn[io] = cur.n; hd[io] = cur.d;
                }
            }
        }
    }
    if (A126342_cache) mem_free(A126342_cache);
    A126342_cache = mem_new(seq_t, K + 1);
    for (size_t k = 0; k <= K; ++k)
        A126342_cache[k] = hd[(k + 2) * W + k];
    A126342_K = K;
    A126342_have = true;
    mem_free(hn);
    mem_free(hd);
}

seq_t a(idx_t n)
{
    size_t k = (size_t)n;
    if (!A126342_have || k > A126342_K) {
        size_t K = 32;
        if (A126342_have && 2 * A126342_K > K) K = 2 * A126342_K;
        if (k > K) K = k;
        A126342_build(K);
    }
    return A126342_cache[k];
}
