/*
 * A157283  Triangle read by rows: T(n,k) is the determinant of the k X k
 *          matrix, values taken from A126988 with columns starting on the
 *          first column and rows finishing on the n-th row.
 * https://oeis.org/A157283
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = det of the k X k matrix [M(i,j)], i = n-k+1..n, j =
 *            1..k, where M(i,j) = i/j if j divides i, else 0 (A126988); T(n,0) = 1.
 *            Big build: Bareiss fraction-free elimination.  Fixed widths: elimination
 *            over Z/2^w, pivoting on an entry of least 2-adic valuation (all others in
 *            the block are multiples of it), so the determinant is exact mod 2^w
 * Range:     i8 n <= 58, i16 n <= 304, i32 n <= 1604, i64 n <= 10010,
 *            i128 n <= 10010, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   isqrt_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/isqrt_u64.h"

#ifndef __cplusplus
static int A157283_val(seq_t x)              /* x != 0 */
{
    int v = 0;
    while ((x & 1) == 0) { x >>= 1; v++; }
    return v;
}
#endif

seq_t a(idx_t n)
{
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    while (r > 0 && r * (r + 1) / 2 > n)
        r--;
    idx_t k = n - r * (r + 1) / 2;

    if (k == 0)
        return (seq_t)1;

    seq_t *A = mem_new(seq_t, k * k);
    for (idx_t i = 0; i < k; i++) {
        idx_t row = r - k + 1 + i;
        for (idx_t j = 0; j < k; j++) {
            idx_t col = j + 1;
            A[i * k + j] = (row % col == 0) ? (seq_t)(row / col) : (seq_t)0;
        }
    }

#ifdef __cplusplus
    seq_t prev = 1;
    int sign = 1;
    bool zero = false;
    for (idx_t p = 0; p + 1 < k; p++) {
        if (A[p * k + p] == 0) {
            idx_t s = p + 1;
            while (s < k && A[s * k + p] == 0)
                s++;
            if (s == k) {
                zero = true;
                break;
            }
            for (idx_t j = 0; j < k; j++) {
                seq_t t = A[p * k + j];
                A[p * k + j] = A[s * k + j];
                A[s * k + j] = t;
            }
            sign = -sign;
        }
        seq_t piv = A[p * k + p];
        for (idx_t i = p + 1; i < k; i++) {
            seq_t aip = A[i * k + p];
            for (idx_t j = p + 1; j < k; j++) {
                A[i * k + j] = (A[i * k + j] * piv - aip * A[p * k + j]) / prev;
            }
            A[i * k + p] = 0;
        }
        prev = piv;
    }

    seq_t result = 0;
    if (!zero) {
        result = A[(k - 1) * k + (k - 1)];
        if (sign < 0)
            result = -result;
    }
#else
    seq_t result = 1;
    for (idx_t p = 0; p < k; p++) {
        idx_t bi = k, bj = k;
        int bv = 1 << 20;
        for (idx_t i = p; i < k && bv > 0; i++)
            for (idx_t j = p; j < k; j++) {
                seq_t x = A[i * k + j];
                if (x == 0) continue;
                int v = A157283_val(x);
                if (v < bv) { bv = v; bi = i; bj = j; if (v == 0) break; }
            }
        if (bi == k) { result = 0; break; }
        if (bi != p) {
            for (idx_t j = 0; j < k; j++) { seq_t t = A[p * k + j]; A[p * k + j] = A[bi * k + j]; A[bi * k + j] = t; }
            result = -result;
        }
        if (bj != p) {
            for (idx_t i = 0; i < k; i++) { seq_t t = A[i * k + p]; A[i * k + p] = A[i * k + bj]; A[i * k + bj] = t; }
            result = -result;
        }
        seq_t piv = A[p * k + p], u = piv >> bv, inv = u;
        for (int it = 0; it < 8; it++) inv *= (seq_t)2 - u * inv;     /* u odd: u^-1 mod 2^w */
        result *= piv;
        for (idx_t i = p + 1; i < k; i++) {
            seq_t x = A[i * k + p];
            if (x == 0) continue;
            seq_t f = (x >> bv) * inv;                /* f * piv = x (mod 2^w) */
            for (idx_t j = p; j < k; j++) A[i * k + j] -= f * A[p * k + j];
        }
    }
#endif
    mem_free(A);
    return result;
}
