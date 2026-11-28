/*
 * A173765  Partial sums of A005200.
 * https://oeis.org/A173765
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i=1..n} A005200(i), where A005200 has g.f. A(x) =
 *            T(x)*(1 + A(x) - A(x^2)), T(x) = g.f. of A000081
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 22, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A005200_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static int A005200_seq_is_big(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 130; i++) x = x * 2;
    return !(x == 0);
}

static seq_t A005200_u128_to_seq(unsigned __int128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

static seq_t *A005200_T = NULL;
static seq_t *A005200_S = NULL;
static seq_t *A005200_A = NULL;
static seq_t *A173765_P = NULL;
static idx_t A005200_N = 0;
static idx_t A005200_cap = 0;

static seq_t A005200_exact_div(seq_t s, idx_t m) {
    if (A005200_seq_is_big()) return s / (seq_t)m;
    int e = 0;
    idx_t o = m;
    while ((o & 1) == 0) { o >>= 1; e++; }
    unsigned __int128 inv = o;
    for (int i = 0; i < 7; i++) inv *= (unsigned __int128)2 - (unsigned __int128)o * inv;
    int w = (int)(sizeof(seq_t) * 8);
    if (e >= w) return 0;
    seq_t r = (s >> e) * A005200_u128_to_seq(inv);
    if (e > 0) r &= (((seq_t)1 << (w - e)) - 1);
    return r;
}

static void A005200_extend(idx_t n) {
    if (n <= A005200_N) return;
    if (n + 1 > A005200_cap) {
        idx_t nc = A005200_cap ? A005200_cap : 64;
        while (nc < n + 1) nc *= 2;
        A005200_T = A005200_grow_zero(A005200_T, A005200_cap, nc);
        A005200_S = A005200_grow_zero(A005200_S, A005200_cap, nc);
        A005200_A = A005200_grow_zero(A005200_A, A005200_cap, nc);
        A173765_P = A005200_grow_zero(A173765_P, A005200_cap, nc);
        A005200_cap = nc;
    }
    for (idx_t m = A005200_N + 1; m <= n; m++) {
        if (m == 1) {
            A005200_T[1] = 1;
        } else {
            seq_t sum = 0;
            for (idx_t k = 1; k <= m - 1; k++) sum += A005200_S[k] * A005200_T[m - k];
            A005200_T[m] = A005200_exact_div(sum, m - 1);
        }
        {
            seq_t s = 0;
            for (idx_t d = 1; d * d <= m; d++) {
                if (m % d == 0) {
                    idx_t q = m / d;
                    s += (seq_t)d * A005200_T[d];
                    if (q != d) s += (seq_t)q * A005200_T[q];
                }
            }
            A005200_S[m] = s;
        }
        {
            seq_t sum = 0;
            for (idx_t k = 1; k <= m; k++) {
                idx_t j = m - k;
                seq_t b;
                if (j == 0) b = 1;
                else if (j % 2 == 1) b = A005200_A[j];
                else b = A005200_A[j] - A005200_A[j / 2];
                sum += A005200_T[k] * b;
            }
            A005200_A[m] = sum;
        }
        A173765_P[m] = A173765_P[m - 1] + A005200_A[m];
    }
    A005200_N = n;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    A005200_extend(n);
    return A173765_P[n];
}
