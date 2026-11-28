/*
 * A351154  a(n) is the permanent of the n X n matrix M(n) that is defined as
 *          M[i,j,n] = A351153(n, min(i, j)) + abs(i - j).
 * https://oeis.org/A351154
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M[i,j] = T(n,min(i,j)) +
 *            |i-j|, with T(n,k) = 1 + (k-1)*(n+1) - (k-1)*k/2 (A351153);
 *            computed by Ryser's formula with Gray code, a(0) = 1
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    int N = (int)n;
    seq_t *M = mem_new(seq_t, (size_t)(N * N));
    seq_t *rs = mem_new(seq_t, (size_t)N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int k = (i < j ? i : j) + 1;           /* 1-indexed min */
            int d = (i > j) ? (i - j) : (j - i);
            seq_t t = (seq_t)1 + (seq_t)(k - 1) * ((seq_t)N + 1)
                      - (seq_t)((k - 1) * k / 2);
            M[i * N + j] = t + (seq_t)d;
        }
    }
    seq_t pos = 0, neg = 0;
    unsigned long long total = 1ULL << N;
    unsigned long long gray = 0;
    int cnt = 0;
    for (unsigned long long g = 1; g < total; g++) {
        int bit = 0;
        unsigned long long x = g;
        while (!(x & 1ULL)) { x >>= 1; bit++; }
        gray ^= (1ULL << bit);
        if (gray & (1ULL << bit)) {
            cnt++;
            for (int i = 0; i < N; i++) rs[i] += M[i * N + bit];
        } else {
            cnt--;
            for (int i = 0; i < N; i++) rs[i] -= M[i * N + bit];
        }
        seq_t prod = rs[0];
        for (int i = 1; i < N; i++) prod *= rs[i];
        if (((N - cnt) & 1) == 0) pos += prod;
        else neg += prod;
    }
    seq_t res = pos - neg;
    mem_free(M);
    mem_free(rs);
    return res;
}
