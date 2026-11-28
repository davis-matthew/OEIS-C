/*
 * A162201  First differences of A162200.
 * https://oeis.org/A162201
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(1)=0, a(2)=2; for n>=3, with d(m) = (prime(m+3)-prime(m+1))/2
 *            (A052288): a(n) = d(n-2) if n even, a(n) = 2 - d(n-2) if n odd.
 *            Primes by trial division
 * Range:     i8 n <= 85, i16 n <= 85, i32 n <= 85, i64 n <= 85, i128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *A162201_pr = NULL;
static size_t A162201_len = 0, A162201_cap = 0;

static uint64_t A162201_prime(uint64_t k)
{
    if (A162201_cap == 0) {
        A162201_cap = 64;
        A162201_pr = (uint64_t *)malloc(A162201_cap * sizeof(uint64_t));
    }
    uint64_t cand = A162201_len ? A162201_pr[A162201_len - 1] + 1 : 2;
    while (A162201_len < k) {
        int ok = 1;
        for (size_t i = 0; i < A162201_len; i++) {
            uint64_t p = A162201_pr[i];
            if (p * p > cand) break;
            if (cand % p == 0) { ok = 0; break; }
        }
        if (ok) {
            if (A162201_len >= A162201_cap) {
                A162201_cap <<= 1;
                A162201_pr = (uint64_t *)realloc(A162201_pr, A162201_cap * sizeof(uint64_t));
            }
            A162201_pr[A162201_len++] = cand;
        }
        cand++;
    }
    return A162201_pr[k - 1];
}

seq_t a(idx_t n)
{
    if (n <= 1) return 0;
    if (n == 2) return 2;
    uint64_t m = (uint64_t)n - 2;
    uint64_t hi = A162201_prime(m + 3);
    uint64_t lo = A162201_prime(m + 1);
    seq_t d = (seq_t)((hi - lo) / 2);
    if ((n & 1) == 0) return d;
    return (seq_t)2 - d;
}
