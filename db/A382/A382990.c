/*
 * A382990  a(n) is the total number of interior points of over all
 *          (>=,>=)-polyominoes of length n.
 * https://oeis.org/A382990
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (3^(n+1) + 8*T(n) + 8*T(n+1) - 5*T(n+2) - 3*T(n+3) +
 *            T(n+4))/2 for n > 2, a(0)=a(1)=a(2)=0, where T(n) = A002426(n)
 *            (central trinomial coefficients, computed by a wrap-safe
 *            additive trinomial triangle)
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 20, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t *a382990_central(idx_t m) {
    /* returns array t[0..m] of central trinomial coefficients */
    idx_t w = 2 * m + 3, r, j;
    seq_t *cur = mem_new(seq_t, w);
    seq_t *nxt = mem_new(seq_t, w);
    seq_t *t = mem_new(seq_t, m + 1);
    idx_t c = m + 1; /* center index */
    cur[c] = 1;
    t[0] = 1;
    for (r = 1; r <= m; r++) {
        for (j = c - r; j <= c + r; j++) {
            seq_t v = cur[j];
            if (j > 0) v += cur[j - 1];
            v += cur[j + 1];
            nxt[j] = v;
        }
        for (j = c - r; j <= c + r; j++) cur[j] = nxt[j];
        t[r] = cur[c];
    }
    mem_free(cur);
    mem_free(nxt);
    return t;
}

seq_t a(idx_t n) {
    seq_t *t;
    seq_t p3 = 1, res;
    long long R;
    idx_t i;
    if (n < 3) return 0;
    t = a382990_central(n + 4);
    for (i = 0; i <= n; i++) p3 = p3 * 3;
    /* p3 = 3^(n+1) */
    res = (p3 >> 1)
        + (seq_t)8 * (t[n] >> 1)
        + (seq_t)8 * (t[n + 1] >> 1)
        + (t[n + 4] >> 1)
        - (seq_t)5 * (t[n + 2] >> 1)
        - (seq_t)3 * (t[n + 3] >> 1);
    R = 1
        + 8 * (long long)(t[n] & 1)
        + 8 * (long long)(t[n + 1] & 1)
        - 5 * (long long)(t[n + 2] & 1)
        - 3 * (long long)(t[n + 3] & 1)
        + (long long)(t[n + 4] & 1);
    R /= 2;
    if (R >= 0) res = res + (seq_t)R;
    else res = res - (seq_t)(-R);
    mem_free(t);
    return res;
}
