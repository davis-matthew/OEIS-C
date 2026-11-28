/*
 * A127741  a(n) = (n+1) * A005493(n).
 * https://oeis.org/A127741
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n+1) * A005493(n), where A005493(n) = Sum_{k=0..n}
 *            T(n,k), T = Aitken's array (Bell triangle): T(0,0)=1,
 *            T(r,0)=T(r-1,r-1), T(r,k)=T(r,k-1)+T(r-1,k-1)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 22, u128 n <= 39,
 *            big any n
 * Validated: full, pass, 251 terms through n = 250 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A005493_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A005493_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t A005493_a(idx_t n) {
    seq_t *row = A005493_alloc_zero(n + 1);
    seq_t *nxt = A005493_alloc_zero(n + 1);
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
    A005493_release(row, n + 1);
    A005493_release(nxt, n + 1);
    return s;
}

seq_t a(idx_t n) {
    return ((seq_t)n + 1) * A005493_a(n);
}
