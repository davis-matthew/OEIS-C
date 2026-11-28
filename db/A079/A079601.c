/*
 * A079601  (A000670(2*p - 1) - 1)/(6*p) where p runs through the primes.
 * https://oeis.org/A079601
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A000670(2*p - 1) - 1)/(6*p), p = prime(n); A000670(n) =
 *            Sum_{k=1..n} binomial(n,k)*A000670(n-k), A000670(0) = 1
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 6,
 *            big any n
 * Validated: full, pass, 47 terms through n = 47 (2026-11-26)
 * Helpers:   mem, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/nth_prime.h"

static seq_t A079601_fubini(idx_t m) {
    seq_t *A = mem_new(seq_t, m + 1);
    seq_t *C = mem_new(seq_t, m + 1);
    idx_t i, k;
    seq_t r;
    A[0] = 1;
    C[0] = 1;
    for (i = 1; i <= m; i++) {
        seq_t s = 0;
        C[i] = 0;
        for (k = i; k >= 1; k--) C[k] += C[k - 1];
        for (k = 1; k <= i; k++) s += C[k] * A[i - k];
        A[i] = s;
    }
    r = A[m];
    mem_free(A);
    mem_free(C);
    return r;
}

seq_t a(idx_t n) {
    idx_t p = (idx_t)nth_prime(n);
    seq_t f = A079601_fubini(2 * p - 1);
    return (f - 1) / ((seq_t)6 * (seq_t)p);
}
