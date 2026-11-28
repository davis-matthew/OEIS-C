/*
 * A026969  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A026637.
 * https://oeis.org/A026969
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), with T(n,0)=T(n,n)=1,
 *            T(n,1)=T(n,n-1)=floor((3n-1)/2) for n>=1,
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) for 2<=k<=n-2, n>=4
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 2);
    if (!row) return (seq_t)0;

    row[0] = (seq_t)1;
    for (size_t r = 1; r <= N; ++r) {
        if (r >= 4) {
            for (size_t k = r - 2; k >= 2; --k)
                row[k] = row[k - 1] + row[k];
        }
        seq_t v = ((seq_t)3 * (seq_t)r - (seq_t)1) / (seq_t)2;
        row[1] = v;
        row[r - 1] = (r == 1) ? (seq_t)1 : v;
        row[r] = (seq_t)1;
        if (r == 1) { row[0] = (seq_t)1; row[1] = (seq_t)1; }
    }

    seq_t sum = (seq_t)0;
    for (size_t k = 0; k + 3 <= N; ++k)
        sum += row[k] * row[k + 3];

    mem_free(row);
    return sum;
}
