/*
 * A355957  Different Fiedler pencils with repetitions of degree n.
 * https://oeis.org/A355957
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{g=1..n} A005189(1+g)*A005189(n-g+2); A005189(k) =
 *            2*(k-1)*A005189(k-1) - (k-2)^2*A005189(k-2),
 *            A005189(0)=A005189(1)=A005189(2)=1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 11, u64 n <= 18, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    long long m = (long long)n + 2;
    long long i, g;
    seq_t *A = mem_new(seq_t, m + 1);
    seq_t res = (seq_t)0;
    A[0] = (seq_t)1;
    A[1] = (seq_t)1;
    A[2] = (seq_t)1;
    for (i = 3; i <= m; i++) {
        seq_t c1 = (seq_t)(i - 1);
        seq_t c2 = (seq_t)(i - 2);
        A[i] = (seq_t)2 * c1 * A[i - 1] - c2 * c2 * A[i - 2];
    }
    for (g = 1; g <= (long long)n; g++) {
        res += A[1 + g] * A[(long long)n - g + 2];
    }
    mem_free(A);
    return res;
}
