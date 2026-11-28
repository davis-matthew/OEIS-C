/*
 * A089292  G.f.: Product_{m>=1} 1/(1-x^m)^A018819(m).
 * https://oeis.org/A089292
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: Product_{m>=1} 1/(1-x^m)^A018819(m), where A018819(0) = 1,
 *            * A018819(2k+1) = A018819(2k), A018819(2k) = A018819(2k-1) +
 *            A018819(k). * Arbitrary precision: Euler transform a(0) = 1, *
 *            a(n) = (1/n) * Sum_{k=1..n} c(k) a(n-k), c(k) = Sum_{d|k}
 *            d*A018819(d). * Fixed width: multiply successively...
 * Range:     u8 n <= 6, u16 n <= 14, u32 n <= 47, u64 n <= 114, u128 n <= 282,
 *            big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

static seq_t *A089292_cache = NULL;
static idx_t A089292_size = 0;

static void A089292_fill_euler(seq_t *b, seq_t *r, idx_t top)
{
    seq_t *c = mem_new(seq_t, top + 1);
    for (idx_t d = 1; d <= top; ++d) {
        seq_t v = (seq_t)d * b[d];
        for (idx_t k = d; k <= top; k += d)
            c[k] += v;
    }
    r[0] = (seq_t)1;
    for (idx_t m = 1; m <= top; ++m) {
        seq_t s = (seq_t)0;
        for (idx_t k = 1; k <= m; ++k)
            s += c[k] * r[m - k];
        r[m] = s / (seq_t)m;
    }
    mem_free(c);
}

static void A089292_fill_product(seq_t *b, seq_t *r, idx_t top)
{
    seq_t *mc = mem_new(seq_t, top + 1);
    r[0] = (seq_t)1;
    for (idx_t m = 1; m <= top; ++m) {
        idx_t K = top / m;
        seq_t e = b[m];
        mc[0] = (seq_t)1;
        for (idx_t k = 1; k <= K; ++k) {
            /* mc[k] = mc[k-1] * (e+k-1) / k, kept exact without overflow */
            seq_t kk = (seq_t)k;
            seq_t g = gcd(mc[k - 1], kk);
            seq_t num = e + (seq_t)(k - 1);
            mc[k] = (mc[k - 1] / g) * (num / (kk / g));
        }
        for (idx_t j = top; j >= m; --j) {
            seq_t s = (seq_t)0;
            idx_t k = 1;
            for (idx_t t = m; t <= j; t += m, ++k)
                s += mc[k] * r[j - t];
            r[j] += s;
            if (j == m)
                break;
        }
    }
    mem_free(mc);
}

static void A089292_fill(idx_t n)
{
    if (n + 1 <= A089292_size)
        return;
    bool is_big = ((seq_t)0 - (seq_t)1) < (seq_t)0;
    idx_t N = n + 1;
    if (is_big && N < 2 * A089292_size)
        N = 2 * A089292_size;
    if (N < 64)
        N = 64;
    idx_t top = N - 1;

    seq_t *b = mem_new(seq_t, top + 1);
    seq_t *r = mem_new(seq_t, top + 1);
    b[0] = (seq_t)1;
    for (idx_t i = 1; i <= top; ++i) {
        if (i & 1)
            b[i] = b[i - 1];
        else
            b[i] = b[i - 1] + b[i / 2];
    }
    if (is_big)
        A089292_fill_euler(b, r, top);
    else
        A089292_fill_product(b, r, top);
    mem_free(b);
    if (A089292_cache != NULL)
        mem_free(A089292_cache);
    A089292_cache = r;
    A089292_size = top + 1;
}

seq_t a(idx_t n)
{
    A089292_fill(n);
    return A089292_cache[n];
}
