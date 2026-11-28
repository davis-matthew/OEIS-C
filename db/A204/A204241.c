/*
 * A204241  Permanent of the n-th principal submatrix of A204158.
 * https://oeis.org/A204241
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix [M(i,j)], M(i,j) =
 *            max(3i-2j, 3j-2i), 1<=i,j<=n (A204158 principal submatrix);
 *            computed by subset DP over columns
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A204241_entry(int i, int j)
{
    if (i > j) return (seq_t)(3 * i - 2 * j);
    return (seq_t)(3 * j - 2 * i);
}

seq_t a(idx_t n)
{
    int N = (int)n;
    if (N <= 0) return (seq_t)0;
    size_t size = (size_t)1 << N;
    seq_t *f = mem_new(seq_t, size);
    unsigned char *pc = (unsigned char *)calloc(size, 1);
    seq_t *M = mem_new(seq_t, (size_t)N * (size_t)N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            M[i * N + j] = A204241_entry(i + 1, j + 1);

    f[0] = (seq_t)1;
    for (size_t mask = 1; mask < size; mask++) {
        pc[mask] = (unsigned char)(pc[mask >> 1] + (mask & 1));
        int row = pc[mask] - 1; /* 0-based row assigned to this mask's last column */
        seq_t s = (seq_t)0;
        for (int j = 0; j < N; j++) {
            if (mask & ((size_t)1 << j)) {
                s += f[mask ^ ((size_t)1 << j)] * M[row * N + j];
            }
        }
        f[mask] = s;
    }
    seq_t res = f[size - 1];
    mem_free(f);
    mem_free(M);
    free(pc);
    return res;
}
