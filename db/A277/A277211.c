/*
 * A277211  Number of n X n X n triangular 0..1 arrays with no 2 X 2 X 2
 *          subblock having three equal elements.
 * https://oeis.org/A277211
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A007017(n-1) for n>0, a(0) = 1 (computed by
 *            transfer-matrix DP)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 15, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A007017_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A007017_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t A007017_a(idx_t n)
{
    size_t m = (size_t)n + 1;
    size_t maxlen = (size_t)1 << m;
    seq_t *cur = A007017_alloc_zero((idx_t)maxlen);
    seq_t *nxt = A007017_alloc_zero((idx_t)maxlen);
    seq_t *tmp;
    seq_t total = 0;
    size_t len = 2, st, k, i, j;

    cur[0] = 1;

    for (i = 0; i + 1 < m; i++) {
        size_t nlen = len * 2;
        for (k = 0; k < nlen; k++) nxt[k] = 0;
        for (st = 0; st < len; st++) {
            if (cur[st] != 0) {
                nxt[st << 1] += cur[st];
                nxt[(st << 1) | 1] += cur[st];
            }
        }
        tmp = cur; cur = nxt; nxt = tmp;
        len = nlen;

        for (j = 1; j <= i + 1; j++) {
            for (k = 0; k < len; k++) nxt[k] = 0;
            for (st = 0; st < len; st++) {
                unsigned p, q, r2, b;
                if (cur[st] == 0) continue;
                p = (unsigned)((st >> (j - 1)) & 1);
                q = (unsigned)((st >> j) & 1);
                r2 = (j <= i) ? (unsigned)((st >> (j + 1)) & 1) : 2u;
                for (b = 0; b < 2; b++) {
                    size_t ns;
                    if (p == q && q == b) continue;
                    if (j <= i && q == r2 && r2 == b) continue;
                    ns = (st & ~((size_t)1 << j)) | ((size_t)b << j);
                    nxt[ns] += cur[st];
                }
            }
            tmp = cur; cur = nxt; nxt = tmp;
        }
    }

    for (st = 0; st < len; st++) total += cur[st];
    A007017_release(cur, (idx_t)maxlen);
    A007017_release(nxt, (idx_t)maxlen);
    return total;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    return (seq_t)2 * A007017_a(n - 1);
}
