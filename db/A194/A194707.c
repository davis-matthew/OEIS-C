/*
 * A194707  Triangle read by rows: T(k,m) = number of occurrences of k in the
 *          last section of the set of partitions of (7 + m).
 * https://oeis.org/A194707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(k,j) = A182703(7+j,k), 1 <= j <= k (row k, column j). With p =
 *            A000041 and U(m,k) = sum_{i>=1} p(m-i*k) (occurrences of k in
 *            all partitions of m): A182703(m,1) = p(m-1), A182703(m,k) =
 *            U(m,k) - U(m-1,k)
 * Range:     u8 n <= 1275, u16 n <= 1275, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A194707_p = NULL;
static idx_t A194707_pmax = 0;

static void A194707_ensure(idx_t limit)
{
    if (A194707_p && limit <= A194707_pmax) return;
    A194707_p = mem_resize(seq_t, A194707_p, limit + 1);
    for (idx_t i = 0; i <= limit; ++i) A194707_p[i] = 0;
    A194707_p[0] = 1;
    for (idx_t part = 1; part <= limit; ++part)
        for (idx_t s = part; s <= limit; ++s)
            A194707_p[s] += A194707_p[s - part];
    A194707_pmax = limit;
}

/* occurrences of part k in all partitions of m */
static seq_t A194707_occ(idx_t m, idx_t k)
{
    seq_t acc = 0;
    idx_t cur = m;
    while (cur >= k) {
        acc += A194707_p[cur - k];
        cur -= k;
    }
    return acc;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    /* row k: smallest k with k(k+1)/2 >= n */
    idx_t k = 1;
    while (k * (k + 1) / 2 < n) ++k;
    idx_t j = n - k * (k - 1) / 2;   /* column, 1..k */
    idx_t r = 7 + j;

    A194707_ensure(r);

    if (k == 1) return A194707_p[r - 1];
    return A194707_occ(r, k) - A194707_occ(r - 1, k);
}
