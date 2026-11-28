/*
 * A096812  Forwards row convergent of triangle A096811, in which A096811(n,k)
 *          equals the k-th term of the convolution of the two prior rows
 *          indexed by (n-k) and (k-2).
 * https://oeis.org/A096812
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=a(1)=1; for n>1, a(n) = Sum_{k=0..n-2} A096811(n-2,
 *            n-k-2)*a(k+1); A096811(r,c) = 1 if c<=1 or c==r, else
 *            Sum_{j=1..min(r-c,c-1)} A096811(r-c,j)*A096811(c-2,c-j-1)
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 29, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A096812_tri = NULL;
static size_t A096812_rows = 0;
static size_t A096812_cap = 0;   /* capacity in elements */
static seq_t *A096812_av = NULL;
static size_t A096812_avn = 0;
static size_t A096812_avcap = 0;

static size_t A096812_off(size_t r) { return r * (r + 1) / 2; }

static void A096812_ensure_rows(size_t R)
{
    if (A096812_rows > R) return;
    size_t need = A096812_off(R + 1);
    if (need > A096812_cap) {
        size_t nc = A096812_cap ? A096812_cap : 64;
        while (nc < need) nc <<= 1;
        A096812_tri = mem_resize(seq_t, A096812_tri, nc);
        A096812_cap = nc;
    }
    for (size_t r = A096812_rows; r <= R; ++r) {
        seq_t *row = A096812_tri + A096812_off(r);
        for (size_t k = 0; k <= r; ++k) {
            if (k <= 1 || k == r) {
                row[k] = (seq_t)1;
            } else {
                size_t mj = (r - k < k - 1) ? r - k : k - 1;
                seq_t s = (seq_t)0;
                const seq_t *ra = A096812_tri + A096812_off(r - k);
                const seq_t *rb = A096812_tri + A096812_off(k - 2);
                for (size_t j = 1; j <= mj; ++j)
                    s = s + ra[j] * rb[k - j - 1];
                row[k] = s;
            }
        }
    }
    A096812_rows = R + 1;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N < 2) return (seq_t)1;
    if (N >= A096812_avcap) {
        size_t nc = A096812_avcap ? A096812_avcap : 64;
        while (nc <= N) nc <<= 1;
        A096812_av = mem_resize(seq_t, A096812_av, nc);
        A096812_avcap = nc;
    }
    if (A096812_avn < 2) {
        A096812_av[0] = (seq_t)1;
        A096812_av[1] = (seq_t)1;
        A096812_avn = 2;
    }
    if (N >= A096812_avn) {
        A096812_ensure_rows(N - 2);
        for (size_t m = A096812_avn; m <= N; ++m) {
            const seq_t *row = A096812_tri + A096812_off(m - 2);
            seq_t s = (seq_t)0;
            for (size_t k = 0; k + 2 <= m; ++k)
                s = s + row[m - k - 2] * A096812_av[k + 1];
            A096812_av[m] = s;
        }
        A096812_avn = N + 1;
    }
    return A096812_av[N];
}
