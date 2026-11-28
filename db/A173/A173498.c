/*
 * A173498  Partial sums of A005588.
 * https://oeis.org/A173498
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A005588(i), with A005588(n) = Sum_{d=n..2n}
 *            (T(d) - U(n,d))
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   mem, triangular_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/triangular_seq.h"
#include "../utils/mem.h"

static seq_t *A005588_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A005588_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t A005588_c3(seq_t b)
{
    seq_t t = triangular_seq(b);
    if ((b + 2) % 3 == 0) return t * ((b + 2) / 3);
    return t / 3 * (b + 2);
}

static seq_t *A005588_Nt;

static seq_t A005588_Nh(long long h)
{
    if (h < 0) return (seq_t)0;
    return A005588_Nt[h + 1];
}

static seq_t A005588_G(long long k, long long h)
{
    long long h0 = h - k, j;
    seq_t v;
    if (h0 <= 0) v = (seq_t)0;
    else v = triangular_seq(A005588_Nh(h0 - 1));
    for (j = 1; j <= k; j++) {
        long long hh = h0 + j;
        if (hh < 0) v = (seq_t)0;
        else v = triangular_seq(v + 1);
    }
    return v;
}

static seq_t A005588_a(idx_t n)
{
    long long nn = (long long)n, d, h;
    seq_t sum = 0;
    A005588_Nt = A005588_alloc_zero((idx_t)(nn + 2));
    A005588_Nt[0] = 0;
    for (h = 0; h <= nn; h++) {
        seq_t p = A005588_Nt[h];
        A005588_Nt[h + 1] = triangular_seq(p) + p + 1;
    }
    for (d = nn; d <= 2 * nn; d++) {
        seq_t tot, bad = 0;
        if (d % 2 == 1) {
            long long r = (d + 1) / 2, k = nn - r;
            seq_t b = A005588_Nh(r - 1) - A005588_Nh(r - 2);
            tot = triangular_seq(b);
            if (k <= r - 2) {
                seq_t g = A005588_G(k, r - 1) - A005588_G(k, r - 2);
                bad = triangular_seq(g);
            }
        } else {
            long long r = d / 2, k = nn - r;
            seq_t b = A005588_Nh(r - 1) - A005588_Nh(r - 2);
            seq_t A = A005588_Nh(r - 2) + 1;
            tot = triangular_seq(b) * A + A005588_c3(b);
            if (k <= r - 1) {
                if (k == 0) {
                    bad = triangular_seq(b) * A005588_Nh(r - 2) + A005588_c3(b);
                } else {
                    seq_t lo = A005588_G(k - 1, r - 2);
                    seq_t B = A005588_G(k - 1, r - 1) - lo;
                    bad = triangular_seq(B) * (lo + 1) + A005588_c3(B);
                }
            }
        }
        sum += tot - bad;
    }
    A005588_release(A005588_Nt, (idx_t)(nn + 2));
    A005588_Nt = 0;
    return sum;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t i = 1; i <= n; i++) s += A005588_a(i);
    return s;
}
