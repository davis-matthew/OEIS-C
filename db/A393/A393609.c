/*
 * A393609  Square array A read by descending antidiagonals: A(n,k) =
 *          prime(A035513(n, k)).
 * https://oeis.org/A393609
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = prime(W(n)), where W = A035513 (Wythoff array by
 *            antidiagonals): W(r,c) = F(c+1)*floor(r*phi) + F(c)*(r-1);
 *            prime(m) via a sieve
 * Range:     u8 n <= 29, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *a393609_pr = NULL;
static size_t a393609_cnt = 0;
static uint64_t a393609_lim = 0;

static void a393609_ensure(uint64_t m)
{
    while (a393609_cnt < m) {
        uint64_t lim = a393609_lim < 1024 ? 1024 : a393609_lim * 2;
        uint64_t half = lim / 2 + 1; /* index i represents 2i+1 */
        unsigned char *comp = (unsigned char *)calloc((size_t)half, 1);
        uint32_t *pr;
        size_t cnt = 0;
        uint64_t i, j;
        if (!comp) return;
        for (i = 1; (2 * i + 1) * (2 * i + 1) <= lim; i++)
            if (!comp[i]) {
                uint64_t p = 2 * i + 1;
                for (j = (p * p - 1) / 2; j < half; j += p) comp[j] = 1;
            }
        for (i = 1; 2 * i + 1 <= lim; i++)
            if (!comp[i]) cnt++;
        pr = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
        if (!pr) { free(comp); return; }
        cnt = 0;
        pr[cnt++] = 2;
        for (i = 1; 2 * i + 1 <= lim; i++)
            if (!comp[i]) pr[cnt++] = (uint32_t)(2 * i + 1);
        free(comp);
        free(a393609_pr);
        a393609_pr = pr;
        a393609_cnt = cnt;
        a393609_lim = lim;
    }
}

static uint64_t a393609_isqrt(uint64_t x)
{
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > x) b >>= 2;
    while (b) {
        if (x >= r + b) { x -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t d = 0, prev, off, row, col;
    uint64_t f0, f1, t, w, fl, k;
    const uint64_t CAP = 20000000ULL;
    if (N < 1) return (seq_t)0;
    while ((d + 1) * (d + 2) / 2 < N) ++d;
    prev = d * (d + 1) / 2;
    off = N - prev - 1;
    row = off + 1;
    col = d - off + 1;
    if (col > 60 || row > 100000) return (seq_t)0;
    fl = (row + a393609_isqrt(5 * row * row)) / 2;
    /* F(col), F(col+1) */
    f0 = 0; f1 = 1;
    for (k = 0; k < col; k++) { t = f0 + f1; f0 = f1; f1 = t; }
    w = f1 * fl + f0 * (row - 1);
    if (w > CAP || w < 1) return (seq_t)0;
    a393609_ensure(w);
    if (a393609_cnt < w) return (seq_t)0;
    return (seq_t)a393609_pr[w - 1];
}
