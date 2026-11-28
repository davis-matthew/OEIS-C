/*
 * A050083  Numbers k such that A050080(k) > A050080(k+1).
 * https://oeis.org/A050083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A050080(k) > A050080(k+1); A050080:
 *            b(1)=1, b(2)=4, b(n)=floor(b(n-1)/3) if that is nonzero and not
 *            among b(1..n-2), else 4*b(n-1); computed by direct generation
 * Range:     u8 n <= 9, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A050083_s = NULL;   /* 1-based terms of A050080 */
static idx_t A050083_len = 0;
static idx_t A050083_cap = 0;
static idx_t *A050083_d = NULL;   /* descent positions */
static idx_t A050083_dn = 0;
static idx_t A050083_dcap = 0;

static void A050083_grow(void)
{
    idx_t nc = (A050083_cap == 0) ? 256 : A050083_cap * 2;
    seq_t *t = mem_new(seq_t, (nc + 1));
    if (!t) abort();
    for (idx_t i = 1; i <= A050083_len; ++i) t[i] = A050083_s[i];
    if (A050083_s) mem_free(A050083_s);
    A050083_s = t;
    A050083_cap = nc;
}

static void A050083_push(idx_t k)
{
    if (A050083_dn == A050083_dcap) {
        idx_t nc = (A050083_dcap == 0) ? 64 : A050083_dcap * 2;
        idx_t *t = (idx_t *)malloc((size_t)nc * sizeof(idx_t));
        if (!t) abort();
        for (idx_t i = 0; i < A050083_dn; ++i) t[i] = A050083_d[i];
        if (A050083_d) free(A050083_d);
        A050083_d = t;
        A050083_dcap = nc;
    }
    A050083_d[A050083_dn++] = k;
}

static void A050083_extend(void)
{
    if (A050083_len + 1 > A050083_cap) A050083_grow();
    idx_t i = A050083_len + 1;
    if (i == 1) {
        A050083_s[1] = (seq_t)1;
    } else if (i == 2) {
        A050083_s[2] = (seq_t)4;
    } else {
        seq_t prev = A050083_s[i - 1];
        seq_t cand = prev / (seq_t)3;
        bool rep = (cand == 0);
        if (!rep) {
            for (idx_t j = 1; j + 2 <= i; ++j) {
                if (A050083_s[j] == cand) { rep = true; break; }
            }
        }
        A050083_s[i] = rep ? (seq_t)(prev * (seq_t)4) : cand;
    }
    A050083_len = i;
    if (i >= 2 && A050083_s[i - 1] > A050083_s[i]) A050083_push(i - 1);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A050083_dn < n) A050083_extend();
    return (seq_t)A050083_d[n - 1];
}
