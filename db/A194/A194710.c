/*
 * A194710  Triangle read by rows: T(k,m) = number of occurrences of k in the
 *          last section of the set of partitions of (10 + m).
 * https://oeis.org/A194710
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(k,m) = A182703(10+m,k), 0 if k > 10+m; row k has entries
 *            m=1..k. A182703(r,j) = p(r-1) if j=1, else sum_{c=r,r-k..>=j}
 *            p(c-j) - same for r-1
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A194710_occ(const seq_t *p, idx_t m, idx_t k)
{
    seq_t acc = 0;
    for (idx_t cur = m; cur >= k; cur -= k) {
        acc += p[cur - k];
    }
    return acc;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    /* smallest k with k(k+1)/2 >= n */
    idx_t lo = 0, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= n) hi = mid;
        else lo = mid + 1;
    }
    idx_t k = lo;
    idx_t m = n - (k - 1) * k / 2;
    idx_t r = 10 + m;
    if (k > r) return 0;

    seq_t *p = mem_new(seq_t, (size_t)(r + 1));
    p[0] = 1;
    for (idx_t part = 1; part <= r; ++part)
        for (idx_t s = part; s <= r; ++s)
            p[s] += p[s - part];

    seq_t res;
    if (k == 1) {
        res = p[r - 1];
    } else {
        seq_t u1 = A194710_occ(p, r, k);
        seq_t u2 = A194710_occ(p, r - 1, k);
        res = u1 - u2;
    }
    mem_free(p);
    return res;
}
