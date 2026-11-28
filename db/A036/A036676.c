/*
 * A036676  Used by Polya in calculating A000598.
 * https://oeis.org/A036676
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] x*q(x)*(q(x)^3 - 3*q(x)*q(x^2) + 2*q(x^3))/6, where
 *            q(x) is the g.f. of A000621 with offset 0: q(0) = 1, q(m) =
 *            Sum_{j=0..floor((m-1)/2)} q(m-1-2j)*q(j). Computed as q * e3
 *            with e3 the 3-subset series of q (Newton identities)
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 33 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 4) return 0;
    idx_t N = n; /* indices 0..n-1 */
    seq_t *q = mem_new(seq_t, N);
    seq_t *e2 = mem_new(seq_t, N);
    seq_t *e3 = mem_new(seq_t, N);

    /* detect fixed-width (wrapping) arithmetic */
    seq_t x = 1;
    int i;
    for (i = 0; i < 130; i++) x *= 2;
    int fixed = (x == 0) ? 1 : 0;
    seq_t inv3 = 0;
    if (fixed) {
        seq_t v = 1;
        for (i = 0; i < 8; i++) {
            seq_t t = (seq_t)3 * v;
            t = (seq_t)2 - t;
            v = (seq_t)(v * t);
        }
        inv3 = v;
    }

    q[0] = 1;
    for (idx_t m = 1; m < N; m++) {
        seq_t sum = 0;
        for (idx_t j = 0; 2 * j <= m - 1; j++) sum += q[m - 1 - 2 * j] * q[j];
        q[m] = sum;
    }

    for (idx_t s = 0; s < N; s++) {
        seq_t h = 0;
        for (idx_t k = 0; 2 * k < s; k++) h += q[k] * q[s - k];
        if (s % 2 == 0) {
            seq_t c = q[s / 2];
            if (c % 2 == 0) h += (c / 2) * (c - 1 + (seq_t)(c == 0 ? 1 : 0)) * (seq_t)(c == 0 ? 0 : 1);
            else h += c * ((c - 1) / 2);
        }
        e2[s] = h;
        seq_t t = 0;
        for (idx_t k = 0; k <= s; k++) t += e2[k] * q[s - k];
        seq_t u = 0;
        for (idx_t j = 0; 2 * j <= s; j++) u += q[s - 2 * j] * q[j];
        t -= u;
        if (s % 3 == 0) t += q[s / 3];
        if (fixed) e3[s] = (seq_t)(t * inv3);
        else e3[s] = t / 3;
    }

    seq_t res = 0;
    for (idx_t k = 0; k <= n - 1; k++) res += q[k] * e3[n - 1 - k];

    mem_free(q);
    mem_free(e2);
    mem_free(e3);
    return res;
}
