/*
 * A140741  Sums of rows of the triangle in A140740.
 * https://oeis.org/A140741
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n,k), where T(n,n) = 1 and for 1 <= k < n:
 *            T(n+1,k) = T(n,k) + T(n - n mod k, k) (triangle A140740)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A140741_T = 0;
static seq_t *A140741_S = 0;
static size_t A140741_cap = 0;
static size_t A140741_rows = 0;

static size_t A140741_pos(size_t r, size_t k)
{
    return r * (r - 1) / 2 + (k - 1);
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N > A140741_rows) {
        if (N > A140741_cap) {
            size_t nc = A140741_cap * 2;
            if (nc < N) nc = N;
            if (nc < 64) nc = 64;
            seq_t *nt = mem_new(seq_t, nc * (nc + 1) / 2 + 1);
            seq_t *ns = mem_new(seq_t, nc + 1);
            if (A140741_rows > 0) {
                mem_copy(nt, A140741_T, A140741_rows * (A140741_rows + 1) / 2);
                mem_copy(ns, A140741_S, A140741_rows + 1);
            }
            if (A140741_T) mem_free(A140741_T);
            if (A140741_S) mem_free(A140741_S);
            A140741_T = nt;
            A140741_S = ns;
            A140741_cap = nc;
        }
        for (size_t r = A140741_rows + 1; r <= N; ++r) {
            seq_t sum = 0;
            for (size_t k = 1; k < r; ++k) {
                size_t sub = (r - 1) - ((r - 1) % k);
                seq_t v = A140741_T[A140741_pos(r - 1, k)] + A140741_T[A140741_pos(sub, k)];
                A140741_T[A140741_pos(r, k)] = v;
                sum += v;
            }
            A140741_T[A140741_pos(r, r)] = 1;
            sum += 1;
            A140741_S[r] = sum;
        }
        A140741_rows = N;
    }
    return A140741_S[N];
}
