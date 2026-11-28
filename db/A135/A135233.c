/*
 * A135233  Triangle A007318 * A193554, read by rows.
 * https://oeis.org/A135233
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,n) = 1, T(n,0) = (3^n + 1)/2, otherwise T(n,k) = Sum_{j=0..n-k} (-1)^(n-k+j) C(n,j) 2^j
 * Range:     u8 n <= 20, u16 n <= 65, u32 n <= 230, u64 n <= 902,
 *            u128 n <= 3402, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(uint64_t n, uint64_t k)
{
    if (k > n) return 0;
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

/* (3^n + 1)/2 = 1 + Sum_{i<n} 3^i (exact mod 2^w); the sum uses additions,
   products and Pascal's triangle only */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    if (k == n) return 1;
    if (k == 0) {
        seq_t s = 1, p = 1;
        for (uint64_t i = 0; i < n; i++) { s += p; p *= (seq_t)3; }
        return s;
    }
    seq_t s = 0, p = 1;
    for (uint64_t j = 0; j <= n - k; j++) {
        seq_t t = C(n, j) * p;
        if ((n - k + j) & 1) s -= t; else s += t;
        p *= (seq_t)2;
    }
    return s;
}
