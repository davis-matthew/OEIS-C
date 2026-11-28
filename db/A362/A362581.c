/*
 * A362581  Number of alternating permutations on [2n+1] with 1 in position
 *          n+1.
 * https://oeis.org/A362581
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = binomial(2*n,n)*A000111(n)^2, with A000111 the Euler
 *            up/down numbers
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 11, u128 n <= 19,
 *            big any n
 * Validated: full, pass, 243 terms through n = 242 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A362581_MAXN 1024

static seq_t A362581_buf0[A362581_MAXN];
static seq_t A362581_buf1[A362581_MAXN];
static seq_t A362581_cache[A362581_MAXN];
static seq_t *A362581_prev = A362581_buf0;
static seq_t *A362581_cur = A362581_buf1;
static size_t A362581_done = 0;
static int A362581_init = 0;

static seq_t A000111_a(idx_t n)
{
    size_t k, j;
    if (!A362581_init) {
        A362581_buf0[0] = 1;
        A362581_cache[0] = 1;
        A362581_done = 0;
        A362581_init = 1;
    }
    if (n >= (idx_t)A362581_MAXN)
        return 0;
    while (A362581_done < (size_t)n) {
        seq_t *t;
        k = A362581_done + 1;
        A362581_cur[0] = 0;
        for (j = 1; j <= k; j++) {
            A362581_cur[j] = A362581_cur[j - 1];
            A362581_cur[j] += A362581_prev[k - j];
        }
        A362581_cache[k] = A362581_cur[k];
        t = A362581_prev;
        A362581_prev = A362581_cur;
        A362581_cur = t;
        A362581_done = k;
    }
    return A362581_cache[(size_t)n];
}

seq_t a(idx_t n)
{
    seq_t c = 1;
    seq_t e = A000111_a(n);
    idx_t i;
    for (i = 1; i <= n; i++) {
        c = c * ((seq_t)n + (seq_t)i) / (seq_t)i;
    }
    return c * e * e;
}
