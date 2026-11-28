/*
 * A204448  Permanent of the n-th principal submatrix of A204447.
 * https://oeis.org/A204448
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = 1 except M(i,j) =
 *            0 when (i+j) mod 4 == 2. Computed by DP over rows, tracking how
 *            many columns of each residue class mod 4 are used
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 14, u64 n <= 22, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static const int forb[4] = {2, 1, 0, 3};
    long long N = (long long)n;
    long long C[4], D[4];
    for (int c = 0; c < 4; c++) {
        C[c] = N / 4 + ((c != 0 && c <= N % 4) ? 1 : 0);
        D[c] = C[c] + 1;
    }
    long long size = D[0] * D[1] * D[2] * D[3];
    seq_t *cur = mem_new(seq_t, size);
    seq_t *nxt = mem_new(seq_t, size);
    cur[0] = 1;
    for (long long i = 1; i <= N; i++) {
        int r = (int)(i % 4);
        int f = forb[r];
        for (long long s = 0; s < size; s++) nxt[s] = 0;
        for (long long a0 = 0; a0 < D[0]; a0++)
        for (long long a1 = 0; a1 < D[1]; a1++)
        for (long long a2 = 0; a2 < D[2]; a2++)
        for (long long a3 = 0; a3 < D[3]; a3++) {
            if (a0 + a1 + a2 + a3 != i - 1) continue;
            long long idx = a0 + D[0] * (a1 + D[1] * (a2 + D[2] * a3));
            seq_t v = cur[idx];
            if (v == 0) continue;
            long long av[4] = {a0, a1, a2, a3};
            long long mul[4] = {1, D[0], D[0] * D[1], D[0] * D[1] * D[2]};
            for (int c = 0; c < 4; c++) {
                if (c == f) continue;
                long long avail = C[c] - av[c];
                if (avail <= 0) continue;
                nxt[idx + mul[c]] += v * (seq_t)avail;
            }
        }
        seq_t *t = cur; cur = nxt; nxt = t;
    }
    seq_t res = cur[size - 1];
    mem_free(cur);
    mem_free(nxt);
    return res;
}
