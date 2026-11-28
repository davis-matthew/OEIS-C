/*
 * A275885  Lengths of runs of successive terms in A199134.
 * https://oeis.org/A275885
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th maximal run of consecutive integers in
 *            A199134 (greedy queens below the diagonal); computed by
 *            simulating the greedy queens algorithm
 * Range:     u8 n <= 14000, u16 n <= 14000, u32 n <= 14000, u64 n <= 14000,
 *            u128 n <= 14000, big any n
 * Validated: full, pass, 14000 terms through n = 14000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#define A275885_MAXC   200000
#define A275885_OFF    A275885_MAXC
#define A275885_MAXD  (2 * A275885_MAXC + 1)

static idx_t   A275885_rows = 0;
static uint8_t A275885_col[A275885_MAXC + 1];
static uint8_t A275885_d1[A275885_MAXD];
static uint8_t A275885_d2[A275885_MAXD];
static idx_t  *A275885_below = NULL;
static size_t  A275885_bcap = 0, A275885_blen = 0;

static idx_t A275885_queen(size_t k)  /* k-th (1-based) term of A199134 */
{
    while (A275885_blen < k) {
        ++A275885_rows;
        idx_t r = A275885_rows, c = 1;
        while (1) {
            if (c > A275885_MAXC) exit(EXIT_FAILURE);
            if (A275885_col[c]) { ++c; continue; }
            size_t e1 = (size_t)(r - c + A275885_OFF);
            size_t e2 = (size_t)(r + c);
            if (e1 >= A275885_MAXD || e2 >= A275885_MAXD) exit(EXIT_FAILURE);
            if (!A275885_d1[e1] && !A275885_d2[e2]) break;
            ++c;
        }
        A275885_col[c] = 1;
        A275885_d1[(size_t)(r - c + A275885_OFF)] = 1;
        A275885_d2[(size_t)(r + c)] = 1;
        if (c < r) {
            if (A275885_blen + 1 > A275885_bcap) {
                size_t nc = A275885_bcap ? A275885_bcap * 2 : 16;
                idx_t *t = (idx_t *)realloc(A275885_below, nc * sizeof(idx_t));
                if (!t) exit(EXIT_FAILURE);
                A275885_below = t;
                A275885_bcap = nc;
            }
            A275885_below[A275885_blen++] = r;
        }
    }
    return A275885_below[k - 1];
}

static idx_t  *A275885_runs = NULL;
static size_t  A275885_rcap = 0, A275885_rlen = 0;
static size_t  A275885_pos = 1;
static idx_t   A275885_prev = 0, A275885_cur = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A275885_rlen < (size_t)n) {
        idx_t v = A275885_queen(A275885_pos++);
        if (A275885_cur == 0) {
            A275885_prev = v; A275885_cur = 1;
        } else if (v == A275885_prev + 1) {
            A275885_prev = v; ++A275885_cur;
        } else {
            if (A275885_rlen + 1 > A275885_rcap) {
                size_t nc = A275885_rcap ? A275885_rcap * 2 : 16;
                idx_t *t = (idx_t *)realloc(A275885_runs, nc * sizeof(idx_t));
                if (!t) exit(EXIT_FAILURE);
                A275885_runs = t;
                A275885_rcap = nc;
            }
            A275885_runs[A275885_rlen++] = A275885_cur;
            A275885_prev = v; A275885_cur = 1;
        }
    }
    return (seq_t)A275885_runs[(size_t)n - 1];
}
