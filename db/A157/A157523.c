/*
 * A157523  Triangle T(n, k, q) = (q*(n-k) +1)*T(n-1, k-1, q) + (q*k+1)*T(n-1,
 *          k, q) + q*A157522(n, k)*T(n-2, k-1, q), with T(n, 0, q) = T(n, n,
 *          q) = 1 and q = 1, read by rows.
 * https://oeis.org/A157523
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (n-k+1)*T(n-1,k-1) + (k+1)*T(n-1,k) +
 *            A157522(n,k)*T(n-2,k-1), T(n,0)=T(n,n)=1; a(n) is read by rows
 * Range:     u8 n <= 16, u16 n <= 38, u32 n <= 94, u64 n <= 218,
 *            u128 n <= 607, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static inline seq_t A157522_f(idx_t r, idx_t k)
{
    idx_t q1 = r / 4;
    idx_t q2 = r / 2;
    idx_t q3 = (3 * r) / 4;

    if (k <= q1) return (seq_t)(k + 1);
    if (k <= q2) return (seq_t)(q2 - k + 1);
    if (k <= q3) return (seq_t)(k - q2 + 1);
    return (seq_t)(r - k + 1);
}

static seq_t A157522_a(idx_t r, idx_t k)
{
    return A157522_f(r, k) + A157522_f(r, r - k) - 1;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t offset = 0;
    while (n >= offset + (r + 1)) {
        offset += r + 1;
        r++;
    }
    idx_t k = n - offset;

    seq_t *p2 = mem_new(seq_t, (size_t)r + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)r + 2);
    seq_t *cur = mem_new(seq_t, (size_t)r + 2);

    for (idx_t m = 0; m <= r; m++) {
        cur[0] = 1;
        cur[m] = 1;
        for (idx_t j = 1; j + 1 <= m; j++) {
            seq_t v = ((seq_t)(m - j) + 1) * p1[j - 1]
                    + ((seq_t)j + 1) * p1[j]
                    + A157522_a(m, j) * p2[j - 1];
            cur[j] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    seq_t res = p1[k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
