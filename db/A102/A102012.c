/*
 * A102012  Triangle formed by right half of A101842, read by rows.
 * https://oeis.org/A102012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) for k=-n..n-1 satisfies T(1,-1)=T(1,0)=1 and T(n,k) =
 *            (n-k)*T(n-1,k-1) + T(n-1,k) + (n+k+1)*T(n-1,k+1) (A101842). a(n)
 *            is the triangle of the right half k=0..r-1 of row r, read by
 *            rows
 * Range:     u8 n <= 10, u16 n <= 21, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    long long r = 0;
    while ((idx_t)r * ((idx_t)r + 1) / 2 < n) ++r;
    long long pos = (long long)(n - (idx_t)r * ((idx_t)r - 1) / 2); /* 1..r */

    long long len = 2;
    seq_t *prev = mem_new(seq_t, len);
    prev[0] = 1;
    prev[1] = 1;
    for (long long m = 2; m <= r; ++m) {
        long long nl = 2 * m;
        seq_t *cur = mem_new(seq_t, nl);
        for (long long j = 0; j < nl; ++j) {
            long long k = -m + j;
            seq_t v = 0;
            long long lo = -(m - 1), hi = m - 2;
            if (k - 1 >= lo && k - 1 <= hi)
                v += (seq_t)(m - k) * prev[k - 1 + (m - 1)];
            if (k >= lo && k <= hi)
                v += prev[k + (m - 1)];
            if (k + 1 >= lo && k + 1 <= hi)
                v += (seq_t)(m + k + 1) * prev[k + 1 + (m - 1)];
            cur[j] = v;
        }
        mem_free(prev);
        prev = cur;
        len = nl;
    }
    seq_t res = prev[(pos - 1) + r];
    mem_free(prev);
    return res;
}
