/*
 * A159573  Triangle read by rows, A055248 * (A005493 * 0^(n-k)).
 * https://oeis.org/A159573
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  eigen, nonn, tabl
 * Formula:   T(r,m) = A055248(r,m) * d(m), where d(0)=1, d(m)=A005493(m-1)
 *            for m>=1; A055248(r,m) = Sum_{k=m..r} binomial(r,k); a(n) =
 *            T(r,m), n = r*(r+1)/2 + m
 * Range:     u8 n <= 23, u16 n <= 50, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 51 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/binomial.h"

static seq_t A005493_a(idx_t n) {
    seq_t *row = mem_new(seq_t, (size_t)(n + 1));
    seq_t *nxt = mem_new(seq_t, (size_t)(n + 1));
    row[0] = 1;
    for (idx_t r = 1; r <= n; r++) {
        nxt[0] = row[r - 1];
        for (idx_t k = 1; k <= r; k++)
            nxt[k] = nxt[k - 1] + row[k - 1];
        seq_t *t = row;
        row = nxt;
        nxt = t;
    }
    seq_t s = 0;
    for (idx_t k = 0; k <= n; k++)
        s += row[k];
    mem_free(row);
    mem_free(nxt);
    return s;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t m = n - r * (r + 1) / 2;

    seq_t sum = 0;
    for (idx_t k = m; k <= r; ++k)
        sum += binomial(r, k);

    seq_t d = (m == 0) ? (seq_t)1 : A005493_a(m - 1);
    return sum * d;
}
