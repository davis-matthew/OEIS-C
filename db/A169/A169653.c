/*
 * A169653  Triangle T(n,k) = A008297(n,k) + A008297(n,n-k+1), read by rows.
 * https://oeis.org/A169653
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = (-1)^n (k! + (n-k+1)!) N(n,k), N(n,k) = C(n-1,k-1)^2 - C(n-1,k) C(n-1,k-2)
 *            (Narayana); rows n >= 1, k = 1..n
 * Range:     i8 n <= 11, i16 n <= 28, i32 n <= 67, i64 n <= 191,
 *            i128 n <= 530, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(int64_t ni, int64_t ki)
{
    if (ki < 0 || ni < 0 || ki > ni) return 0;
    uint64_t n = (uint64_t)ni, k = (uint64_t)ki;
    if (n > R || !PC) {
        uint64_t NR = R ? R : 64;
        while (NR < n) NR *= 2;
        mem_free(PC);
        PC = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t i = 0; i <= NR; i++) {
            PC[i * (NR + 1)] = 1;
            for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
        }
        R = NR;
    }
    return PC[n * (R + 1) + k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    int64_t n1 = (int64_t)n - 1, kk = (int64_t)k;
    seq_t nar = C(n1, kk - 1) * C(n1, kk - 1) - C(n1, kk) * C(n1, kk - 2);
    seq_t f1 = 1, f2 = 1;
    for (uint64_t i = 2; i <= k; i++) f1 *= (seq_t)i;
    for (uint64_t i = 2; i <= n - k + 1; i++) f2 *= (seq_t)i;
    seq_t v = (f1 + f2) * nar;
    return (n & 1) ? (seq_t)0 - v : v;
}
