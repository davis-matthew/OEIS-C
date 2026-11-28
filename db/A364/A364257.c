/*
 * A364257  Dirichlet inverse of A364255.
 * https://oeis.org/A364257
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, a(n) = -Sum_{d|n, d<n} A364255(n/d) * a(d), where
 *            A364255(n) = gcd(n, A163511(n))
 * Range:     i8 n <= 161, i16 n <= 17009, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint32_t A364255_pr[70];
static int A364255_np = 0;

static seq_t A364255_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (A364255_np == 0) {
        int np = 0;
        for (uint32_t c = 2; np < 66; c++) {
            int ok = 1;
            for (int j = 0; j < np && A364255_pr[j] * A364255_pr[j] <= c; j++) {
                if (c % A364255_pr[j] == 0) { ok = 0; break; }
            }
            if (ok) A364255_pr[np++] = c;
        }
        A364255_np = np;
    }
    const uint32_t *pr = A364255_pr;

    int r = 0;
    for (idx_t t = n; t; t >>= 1) if (t & 1) r++;

    seq_t result = (seq_t)1;
    idx_t prev = 0, bitpos = 1, t = n;
    int i = 0;
    while (t) {
        if (t & 1) {
            idx_t e = bitpos - prev - 1;
            if (i + 1 == r) e += 1;
            prev = bitpos;
            uint64_t p = pr[i];
            idx_t v = 0;
            idx_t m = n;
            while (v < e && m % p == 0) { m /= p; v++; }
            for (idx_t k = 0; k < v; k++) result *= (seq_t)p;
            i++;
        }
        bitpos++;
        t >>= 1;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    size_t cap = 64, ns = 0;
    idx_t *small = mem_new(idx_t, cap);
    idx_t *large = mem_new(idx_t, cap);
    for (idx_t i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            if (ns == cap) {
                cap *= 2;
                small = mem_resize(idx_t, small, cap);
                large = mem_resize(idx_t, large, cap);
            }
            small[ns] = i;
            large[ns] = n / i;
            ns++;
        }
    }
    size_t nd = 0;
    idx_t *dv = mem_new(idx_t, 2 * ns + 1);
    for (size_t k = 0; k < ns; k++) dv[nd++] = small[k];
    size_t start = ns;
    if (small[ns - 1] == large[ns - 1]) start = ns - 1;
    for (size_t k = start; k > 0; k--) dv[nd++] = large[k - 1];

    seq_t *b = mem_new(seq_t, nd);
    b[0] = (seq_t)1;
    for (size_t x = 1; x < nd; x++) {
        seq_t s = (seq_t)0;
        for (size_t y = 0; y < x; y++) {
            if (dv[x] % dv[y] == 0) {
                s += A364255_a(dv[x] / dv[y]) * b[y];
            }
        }
        b[x] = -s;
    }
    seq_t res = b[nd - 1];
    mem_free(b);
    mem_free(dv);
    mem_free(small);
    mem_free(large);
    return res;
}
