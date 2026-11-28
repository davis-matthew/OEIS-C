/*
 * A387267  Number of dissections of a convex n-gon into quadrilaterals and
 *          pentagons by strictly disjoint diagonals.
 * https://oeis.org/A387267
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n-3) + Sum_{i=1..n-8} T(i)*( T(n-i-4) + T(n-i-7) ) +
 *            Sum_{i=n-7..n-5} T(i)*( 1 + T(n-i-4) ) for n >= 9, T(n) =
 *            A159284(n) = T(n-2) + 2*T(n-3), T(0)=0, T(1)=T(2)=1; a(3..8) =
 *            0,1,1,3,7,8
 * Range:     u8 n <= 14, u16 n <= 26, u32 n <= 50, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: full, pass, 98 terms through n = 100 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static const int small[6] = {0, 1, 1, 3, 7, 8};
    if (n < 9) {
        if (n < 3) return (seq_t)0;
        return (seq_t)small[(int)(n - 3)];
    }
    long long N = (long long)n;
    seq_t *T = mem_new(seq_t, (size_t)(N + 1));
    T[0] = 0;
    T[1] = 1;
    T[2] = 1;
    for (long long i = 3; i <= N; ++i)
        T[i] = T[i - 2] + T[i - 3] * 2;

    seq_t r = T[N - 3];
    for (long long i = 1; i <= N - 8; ++i)
        r += T[i] * (T[N - i - 4] + T[N - i - 7]);
    for (long long i = N - 7; i <= N - 5; ++i)
        r += T[i] * ((seq_t)1 + T[N - i - 4]);

    mem_free(T);
    return r;
}
