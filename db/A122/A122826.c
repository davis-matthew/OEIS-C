/*
 * A122826  Number of free generators of degree n of the primitive Lie algebra
 *          of the Hopf algebra of Free quasi-symmetric functions (or
 *          Malvenuto-Reutenauer algebra of permutations).
 * https://oeis.org/A122826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: 1 - Product_{n>=1} (1-t^n)^A003319(n), where A003319(n) =
 *            n! - Sum_{k=1..n-1} k!*A003319(n-k), A003319(0) = 1. The product
 *            is expanded with exact binomials C(A003319(d), j), using ring
 *            operations only
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

/* fills c[0..n] with A003319 and f[0..n] with factorials (ring ops only) */
static void A122826_conn(seq_t *c, seq_t *f, idx_t n) {
    c[0] = (seq_t)1;
    f[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; i++) {
        f[i] = f[i - 1] * (seq_t)i;
        seq_t r = f[i];
        for (idx_t k = 1; k < i; k++) r -= f[k] * c[i - k];
        c[i] = r;
    }
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t *c = mem_new(seq_t, n + 1);
    seq_t *f = mem_new(seq_t, n + 1);
    seq_t *P = mem_new(seq_t, n + 1);
    seq_t *num = mem_new(seq_t, n + 1);
    seq_t *C = mem_new(seq_t, n + 1);
    A122826_conn(c, f, n);
    P[0] = (seq_t)1;
    for (idx_t d = 1; d <= n; d++) {
        seq_t cd = c[d];
        idx_t J = n / d;
        idx_t jm = 0;
        C[0] = (seq_t)1;
        for (idx_t j = 1; j <= J; j++) {
            if ((seq_t)j > cd) break;
            num[j - 1] = cd - (seq_t)(j - 1);
            seq_t rem = (seq_t)j;
            for (idx_t i = 0; i < j && rem > 1; i++) {
                seq_t g = gcd(num[i], rem);
                if (g > 1) {
                    num[i] /= g;
                    rem /= g;
                }
            }
            seq_t prod = (seq_t)1;
            for (idx_t i = 0; i < j; i++) prod *= num[i];
            C[j] = prod;
            jm = j;
        }
        if (jm == 0) continue;
        for (idx_t m = n; m >= d; m--) {
            seq_t s = P[m];
            idx_t lim = m / d;
            if (lim > jm) lim = jm;
            for (idx_t j = 1; j <= lim; j++) {
                if (j & 1) s -= C[j] * P[m - j * d];
                else s += C[j] * P[m - j * d];
            }
            P[m] = s;
        }
    }
    seq_t res = (seq_t)0 - P[n];
    mem_free(c);
    mem_free(f);
    mem_free(P);
    mem_free(num);
    mem_free(C);
    return res;
}
