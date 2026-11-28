/*
 * A030615  Length of n-th run of digit 3 in A030604.
 * https://oeis.org/A030615
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 3 in the base-6
 *            concatenation of Fibonacci numbers F(0), F(1), F(2), ...
 *            (A030604); computed by exact base-6 digit-array Fibonacci
 *            addition and a scan of the digits
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static unsigned char *A030615_fa = NULL, *A030615_fb = NULL, *A030615_tmp = NULL;
static size_t A030615_la = 0, A030615_lb = 0, A030615_cap = 0;
static size_t *A030615_runs = NULL;
static size_t A030615_nruns = 0, A030615_rcap = 0;
static size_t A030615_cur = 0;
static bool A030615_init = false;

static void A030615_push_run(size_t r)
{
    if (A030615_nruns >= A030615_rcap) {
        size_t nc = A030615_rcap ? A030615_rcap * 2 : 64;
        A030615_runs = (size_t *)realloc(A030615_runs, nc * sizeof(size_t));
        A030615_rcap = nc;
    }
    A030615_runs[A030615_nruns++] = r;
}

static void A030615_emit(unsigned d)
{
    if (d == 3) {
        A030615_cur++;
    } else if (A030615_cur > 0) {
        A030615_push_run(A030615_cur);
        A030615_cur = 0;
    }
}

static void A030615_step(void)
{
    /* emit digits of fa, most significant first */
    for (size_t i = A030615_la; i > 0; --i)
        A030615_emit(A030615_fa[i - 1]);

    /* tmp = fa + fb */
    if (A030615_lb + 2 > A030615_cap) {
        size_t nc = A030615_cap * 2 + 8;
        A030615_fa = (unsigned char *)realloc(A030615_fa, nc);
        A030615_fb = (unsigned char *)realloc(A030615_fb, nc);
        A030615_tmp = (unsigned char *)realloc(A030615_tmp, nc);
        A030615_cap = nc;
    }
    size_t m = A030615_la > A030615_lb ? A030615_la : A030615_lb;
    unsigned carry = 0;
    size_t i;
    for (i = 0; i < m; ++i) {
        unsigned s = carry;
        if (i < A030615_la) s += A030615_fa[i];
        if (i < A030615_lb) s += A030615_fb[i];
        A030615_tmp[i] = (unsigned char)(s % 6);
        carry = s / 6;
    }
    if (carry) A030615_tmp[i++] = (unsigned char)carry;
    size_t lt = i;

    /* rotate: fa <- fb, fb <- tmp, tmp <- old fa */
    unsigned char *old = A030615_fa;
    A030615_fa = A030615_fb;
    A030615_la = A030615_lb;
    A030615_fb = A030615_tmp;
    A030615_lb = lt;
    A030615_tmp = old;
}

seq_t a(idx_t n)
{
    if (!A030615_init) {
        A030615_cap = 16;
        A030615_fa = (unsigned char *)malloc(A030615_cap);
        A030615_fb = (unsigned char *)malloc(A030615_cap);
        A030615_tmp = (unsigned char *)malloc(A030615_cap);
        A030615_fa[0] = 0; A030615_la = 1;   /* F(0) = 0 */
        A030615_fb[0] = 1; A030615_lb = 1;   /* F(1) = 1 */
        A030615_init = true;
    }
    while ((idx_t)A030615_nruns < n)
        A030615_step();
    return (seq_t)A030615_runs[(size_t)(n - 1)];
}
