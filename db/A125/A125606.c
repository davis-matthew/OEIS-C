/*
 * A125606  Row sums of A125605.
 * https://oeis.org/A125606
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A125605(n,k), where T(n,0)=T(n,n)=1 and
 *            T(n,k) = (T(n-1,k-1)+T(n-1,k))/gcd(T(n-1,k-1),T(n-1,k)); a(0)=1
 * Range:     u8 n <= 12, u16 n <= 24, u32 n <= 56, u64 n <= 110,
 *            u128 n <= 205, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A125606_row = NULL;   /* current row of the triangle */
static seq_t *A125606_sums = NULL;  /* memoized row sums */
static size_t A125606_cap = 0;
static size_t A125606_done = 0;     /* number of rows summed so far */

static void A125606_extend(size_t need)
{
    if (A125606_done == 0) {
        A125606_cap = 16;
        A125606_row = mem_new(seq_t, A125606_cap);
        A125606_sums = mem_new(seq_t, A125606_cap);
        A125606_row[0] = 1;
        A125606_sums[0] = 1;
        A125606_done = 1;
    }
    while (A125606_done <= need) {
        size_t r = A125606_done;
        if (r + 1 > A125606_cap) {
            size_t nc = A125606_cap * 2;
            while (nc < r + 1) nc *= 2;
            A125606_row = mem_resize(seq_t, A125606_row, nc);
            A125606_sums = mem_resize(seq_t, A125606_sums, nc);
            A125606_cap = nc;
        }
        A125606_row[r] = 1;
        for (size_t k = r - 1; k >= 1; --k) {
            seq_t l = A125606_row[k - 1];
            seq_t rt = A125606_row[k];
            seq_t g = gcd(l, rt);
            A125606_row[k] = l / g + rt / g;
        }
        A125606_row[0] = 1;
        seq_t s = 0;
        for (size_t k = 0; k <= r; ++k) s += A125606_row[k];
        A125606_sums[r] = s;
        ++A125606_done;
    }
}

seq_t a(idx_t n)
{
    A125606_extend((size_t)n);
    return A125606_sums[(size_t)n];
}
