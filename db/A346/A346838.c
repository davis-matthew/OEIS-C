/*
 * A346838  a(n) = (PolyLog(-n, -i) - exp(i*Pi*n)*PolyLog(-n, i)) * i /
 *          exp(i*Pi*n/2).
 * https://oeis.org/A346838
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (-1)^n * A000111(n); E.g.f. sec(x) - tan(x); A000111 via
 *            Seidel's boustrophedon: E(0,0)=1, E(k,0)=0,
 *            E(k,j)=E(k,j-1)+E(k-1,k-j), A000111(n)=E(n,n)
 * Range:     i8 n <= 6, i16 n <= 9, i32 n <= 15, i64 n <= 23, i128 n <= 38,
 *            big any n
 * Validated: full, pass, 486 terms through n = 485 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A346838_MAXN 20005

static seq_t A346838_buf0[A346838_MAXN];
static seq_t A346838_buf1[A346838_MAXN];
static seq_t A346838_cache[A346838_MAXN];
static seq_t *A346838_prev = A346838_buf0;
static seq_t *A346838_cur = A346838_buf1;
static size_t A346838_done = 0;
static int A346838_init = 0;

static seq_t A000111_a(idx_t n)
{
    size_t k, j;
    if (!A346838_init) {
        A346838_buf0[0] = 1;
        A346838_cache[0] = 1;
        A346838_done = 0;
        A346838_init = 1;
    }
    if (n >= (idx_t)A346838_MAXN)
        return 0;
    while (A346838_done < (size_t)n) {
        seq_t *t;
        k = A346838_done + 1;
        A346838_cur[0] = 0;
        for (j = 1; j <= k; j++) {
            A346838_cur[j] = A346838_cur[j - 1];
            A346838_cur[j] += A346838_prev[k - j];
        }
        A346838_cache[k] = A346838_cur[k];
        t = A346838_prev;
        A346838_prev = A346838_cur;
        A346838_cur = t;
        A346838_done = k;
    }
    return A346838_cache[(size_t)n];
}

seq_t a(idx_t n)
{
    seq_t v = A000111_a(n);
    if (n & 1)
        return -v;
    return v;
}
