/*
 * A105621  Column 2 of triangle A105620.
 * https://oeis.org/A105621
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = S(n+2,2), where S = A105620 = T^(-1/2) is the unit
 *            lower-triangular integer matrix with S^2 = T^(-1), and T =
 *            A105615 (T(r,r)=1, T(r,k) = 2(k+1)T(r,k+1) + Sum_{j=1..r-k-1}
 *            T(j,0)*T(r,j+k+1)). S(n,k) = (Tinv(n,k) - Sum_{k<j<n}
 *            S(n,j)S(j,k)) / 2, S(k,k)=1
 * Range:     i8 n <= 3, i16 n <= 5, i32 n <= 9, i64 n <= 16, i128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A105621_S = NULL;
static long long A105621_rows = 0;

static long long A105621_tri(long long r) { return r * (r + 1) / 2; }

static void A105621_build(long long R)
{
    long long sz = A105621_tri(R);
    seq_t *T = mem_new(seq_t, sz);
    seq_t *Ti = mem_new(seq_t, sz);
    seq_t *S = mem_new(seq_t, sz);

    for (long long r = 0; r < R; ++r) {
        long long st = A105621_tri(r);
        T[st + r] = 1;
        for (long long k = r - 1; k >= 0; --k) {
            seq_t sum = 0;
            for (long long j = 1; j <= r - k - 1; ++j)
                sum += T[A105621_tri(j)] * T[st + j + k + 1];
            T[st + k] = (seq_t)(2 * (k + 1)) * T[st + k + 1] + sum;
        }
    }
    /* inverse of T */
    for (long long n = 0; n < R; ++n) {
        long long sn = A105621_tri(n);
        Ti[sn + n] = 1;
        for (long long k = 0; k < n; ++k) {
            seq_t sum = 0;
            for (long long j = k; j < n; ++j)
                sum += T[sn + j] * Ti[A105621_tri(j) + k];
            Ti[sn + k] = -sum;
        }
    }
    /* square root of Tinv */
    for (long long n = 0; n < R; ++n) {
        long long sn = A105621_tri(n);
        S[sn + n] = 1;
        for (long long k = n - 1; k >= 0; --k) {
            seq_t sum = 0;
            for (long long j = k + 1; j < n; ++j)
                sum += S[sn + j] * S[A105621_tri(j) + k];
            S[sn + k] = (Ti[sn + k] - sum) / 2;
        }
    }
    mem_free(T);
    mem_free(Ti);
    if (A105621_S) mem_free(A105621_S);
    A105621_S = S;
    A105621_rows = R;
}

seq_t a(idx_t n)
{
    long long m = (long long)n + 2;
    if (m >= A105621_rows)
        A105621_build(m + 1);
    return A105621_S[A105621_tri(m) + 2];
}
