/*
 * A026861  T(2n,n+1), T given by A026747.
 * https://oeis.org/A026861
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002212(n+1) - A000108(n+1), where
 *            A002212(0)=A002212(1)=1, A002212(n) = (3(2n-1)*A002212(n-1) -
 *            5(n-2)*A002212(n-2))/(n+1) (convolution form in fixed width),
 *            and A000108(n) = 2*(2n-1)*A000108(n-1)/(n+1), A000108(0)=1
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/gcd_u64.h"

static int a2212_fixed(void) {
    seq_t x = 1;
    int i;
    for (i = 0; i < 300; i++) x = x * 2;
    return x == 0;
}

static seq_t *a2212_grow(seq_t *old, idx_t oldlen, idx_t newcap) {
    seq_t *p = mem_new(seq_t, (size_t)newcap);
    idx_t i;
    for (i = 0; i < newcap; i++) p[i] = 0;
    for (i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

static seq_t *a2212_A = NULL;
static seq_t *a2212_C = NULL;
static idx_t a2212_len = 0;
static idx_t a2212_cap = 0;
static int a2212_mode = -1;

static seq_t A002212_a(idx_t n) {
    if (n < 2) return 1;
    if (a2212_mode < 0) a2212_mode = a2212_fixed();

    if (n >= a2212_cap) {
        idx_t nc = 2 * a2212_cap;
        if (nc < n + 1) nc = n + 1;
        if (nc < 32) nc = 32;
        a2212_A = a2212_grow(a2212_A, a2212_len, nc);
        a2212_C = a2212_grow(a2212_C, a2212_len, nc);
        a2212_cap = nc;
    }

    while (a2212_len <= n) {
        idx_t i = a2212_len;
        if (i < 2) {
            a2212_A[i] = 1;
        } else if (a2212_mode) {
            a2212_A[i] = a2212_A[i - 1] + a2212_C[i - 1];
        } else {
            seq_t t1 = (seq_t)3 * ((seq_t)2 * (seq_t)i - 1) * a2212_A[i - 1];
            seq_t t2 = (seq_t)5 * ((seq_t)i - 2) * a2212_A[i - 2];
            a2212_A[i] = (t1 - t2) / ((seq_t)i + 1);
        }
        if (a2212_mode) {
            seq_t s = 0;
            idx_t k;
            for (k = 0; k <= i; k++) s += a2212_A[k] * a2212_A[i - k];
            a2212_C[i] = s;
        }
        a2212_len++;
    }
    return a2212_A[n];
}

static seq_t A000108_a(idx_t n)
{
    seq_t c = 1;
    idx_t k;
    for (k = 1; k <= n; k++) {
        unsigned long long m = 2ULL * (2ULL * (unsigned long long)k - 1ULL);
        unsigned long long d = (unsigned long long)k + 1ULL;
        unsigned long long r = (unsigned long long)(c % (seq_t)d);
        unsigned long long g = gcd_u64(d, r);
        c /= (seq_t)g;
        d /= g;
        c *= (seq_t)(m / d);
    }
    return c;
}

seq_t a(idx_t n)
{
    return A002212_a(n + 1) - A000108_a(n + 1);
}
