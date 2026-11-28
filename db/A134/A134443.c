/*
 * A134443  A007318^2 * A007248.
 * https://oeis.org/A134443
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*2^(n-k)*A007248(k); second
 *            binomial transform of A007248
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 13, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   mem, sigma_u64_to_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/sigma_u64_to_u64.h"
#include "../utils/mem.h"

static seq_t *A007248_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static uint64_t A007248_r4_u(uint64_t k)
{
    if (k == 0) return 1;
    return 8 * sigma_u64_to_u64(k) - ((k % 4 == 0) ? 32 * sigma_u64_to_u64(k / 4) : 0);
}

static seq_t *A007248_A = NULL;
static idx_t *A007248_P = NULL;
static idx_t A007248_alen = 0;

static seq_t A007248_a(idx_t n)
{
    if (n >= A007248_alen) {
        idx_t newlen = n + 1, m, k;
        A007248_A = A007248_grow_zero(A007248_A, A007248_alen, newlen);
        A007248_P = (idx_t *)realloc(A007248_P, (size_t)newlen * sizeof(idx_t));
        for (m = A007248_alen; m < newlen; m++) A007248_P[m] = (idx_t)sigma_u64_to_u64(2 * m + 1);
        for (m = A007248_alen; m < newlen; m++) {
            seq_t s = 0;
            s += (idx_t)A007248_r4_u(2 * m);
            for (k = 1; k <= m; k++) s -= A007248_A[m - k] * A007248_P[k];
            A007248_A[m] = s;
        }
        A007248_alen = newlen;
    }
    return A007248_A[n];
}

seq_t a(idx_t n)
{
    idx_t k, j;
    seq_t *row = mem_new(seq_t, (size_t)(n + 1));
    seq_t *pw = mem_new(seq_t, (size_t)(n + 1));
    seq_t res = 0;
    row[0] = 1;
    for (j = 1; j <= n; j++) {
        row[j] = 1;
        for (k = j - 1; k >= 1; k--) row[k] = row[k] + row[k - 1];
    }
    pw[0] = 1;
    for (k = 1; k <= n; k++) pw[k] = pw[k - 1] * 2;
    for (k = 0; k <= n; k++)
        res += row[k] * pw[n - k] * A007248_a(k);
    mem_free(row);
    mem_free(pw);
    return res;
}
