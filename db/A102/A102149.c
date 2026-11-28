/*
 * A102149  If mod(n,3)=0 then a(n) = a(n-1), if mod(n,3)=1 then a(n) =
 *          Q(n-2)+Q(n-3), if mod(,n,3)=2 then a(n-3)+a(n-4)+a(n-5), where Q()
 *          = A005185().
 * https://oeis.org/A102149
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(n-1) if n mod 3 = 0; a(n) = Q(n-1)+Q(n-2) if n mod 3 =
 *            1; a(n) = a(n-3)+a(n-4)+a(n-5) if n mod 3 = 2 (for n >= 5), with
 *            a(0..4) = 1,1,2,3,5; Q = A005185 (Q(1)=Q(2)=1,
 *            Q(n)=Q(n-Q(n-1))+Q(n-Q(n-2)))
 * Range:     u8 n <= 25, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    static const int init[5] = {1, 1, 2, 3, 5};
    if (n < 5) return (seq_t)init[n];

    long long N = (long long)n;
    seq_t *Q = mem_new(seq_t, (size_t)(N + 2));
    seq_t *A = mem_new(seq_t, (size_t)(N + 1));

    Q[1] = 1;
    Q[2] = 1;
    for (long long i = 3; i <= N; i++) {
        long long i1 = i - (long long)Q[i - 1];
        long long i2 = i - (long long)Q[i - 2];
        seq_t v = 0;
        if (i1 >= 1 && i1 < i) v += Q[i1];
        if (i2 >= 1 && i2 < i) v += Q[i2];
        Q[i] = v;
    }

    for (int i = 0; i < 5; i++) A[i] = (seq_t)init[i];
    for (long long i = 5; i <= N; i++) {
        long long r = i % 3;
        if (r == 0) A[i] = A[i - 1];
        else if (r == 1) A[i] = Q[i - 1] + Q[i - 2];
        else A[i] = A[i - 3] + A[i - 4] + A[i - 5];
    }

    seq_t res = A[N];
    mem_free(Q);
    mem_free(A);
    return res;
}
