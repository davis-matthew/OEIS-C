/*
 * A008550  Table T(n,k), n>=0 and k>=0, read by antidiagonals: the k-th
 *          column given by the k-th Narayana polynomial.
 * https://oeis.org/A008550
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = Sum_{j=0..k-1} N(k,j+1) n^j, Narayana N(k,i) =
 *            C(k-1,i-1)^2 - C(k-1,i)*C(k-1,i-2); antidiagonals s, T(offset, s-offset)
 * Range:     u8 n <= 36, u16 n <= 67, u32 n <= 155, u64 n <= 381,
 *            u128 n <= 996, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

/* Pascal's triangle in seq_t (additions only) and the Narayana determinant
   identity keep every step exact mod 2^w, so each fitting term is exact. */
static seq_t *C = NULL;     /* C[r*(R+1)+c] for r, c <= R */
static uint64_t R = 0;

static seq_t binom(int64_t r, int64_t c)
{
    if (r < 0 || c < 0 || c > r) return 0;
    return C[(uint64_t)r * (R + 1) + (uint64_t)c];
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t row = N - s * (s + 1) / 2, col = s - row;
    if (col + 1 > R) {
        uint64_t NR = 2 * (col + 1);
        mem_free(C);
        C = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t r = 0; r <= NR; r++)
            for (uint64_t c = 0; c <= NR; c++)
                C[r * (NR + 1) + c] = (c == 0) ? (seq_t)1 : (r == 0 ? (seq_t)0 :
                    C[(r - 1) * (NR + 1) + c - 1] + C[(r - 1) * (NR + 1) + c]);
        R = NR;
    }
    if (col == 0) return 1;
    seq_t res = 0, pw = 1;
    int64_t k = (int64_t)col;
    for (int64_t j = 0; j < k; j++) {
        int64_t i = j + 1;
        seq_t nar = binom(k - 1, i - 1) * binom(k - 1, i - 1) - binom(k - 1, i) * binom(k - 1, i - 2);
        res += nar * pw;
        pw *= (seq_t)row;
    }
    return res;
}
