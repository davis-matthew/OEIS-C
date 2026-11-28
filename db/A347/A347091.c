/*
 * A347091  Sum of A332844 and its Dirichlet inverse.
 * https://oeis.org/A347091
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A332844(n) + A347090(n), where A332844 has Dirichlet g.f.
 *            zeta(s)*zeta(s-1)*zeta(2s) and A347090 is its Dirichlet inverse
 *            (both multiplicative, computed per prime power)
 * Range:     u8 n <= 71, u16 n <= 12959, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static void A347091_pp(idx_t p, int e, seq_t *g, seq_t *h)
{
    seq_t c[72];
    seq_t h2[72];
    seq_t P = (seq_t)p;
    seq_t P2 = P * P;
    seq_t S = 1;      /* 1 + p^2 + ... + p^(2m) */
    seq_t P2m = 1;    /* p^(2m) */
    c[0] = 1;
    for (int k = 1; k <= e; k++) {
        int m = k / 2;
        if (k % 2 == 0) {
            P2m = P2m * P2;
            S = S + P2m;
        }
        seq_t f = S;
        if (k % 2 == 1) f = f * P;
        c[k] = c[k - 1] + f;
    }
    h2[0] = 1;
    for (int k = 1; k <= e; k++) {
        seq_t s = 0;
        for (int j = 0; j < k; j++) s += h2[j] * c[k - j];
        h2[k] = (seq_t)0 - s;
    }
    *g = c[e];
    *h = h2[e];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t rem = n;
    seq_t G = 1, H = 1;
    for (idx_t p = 2; p * p <= rem; ++p) {
        if (rem % p == 0) {
            int e = 0;
            while (rem % p == 0) { rem /= p; ++e; }
            seq_t g, h;
            A347091_pp(p, e, &g, &h);
            G = G * g;
            H = H * h;
        }
    }
    if (rem > 1) {
        seq_t g, h;
        A347091_pp(rem, 1, &g, &h);
        G = G * g;
        H = H * h;
    }
    return G + H;
}
