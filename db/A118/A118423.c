/*
 * A118423  Positions of high-water marks of A118421.
 * https://oeis.org/A118423
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th strict record (high-water mark) of
 *            A118421, where A118421(m) = number of integer solutions to m =
 *            x^2 + (2y)^2 + z(z+1)/2. Computed by sieve: count r(m) of
 *            x^2+4y^2=m, then A118421(m) = 2*sum_{T triangular <= m} r(m-T),
 *            scanning m upward and doubling the scan limit as...
 * Range:     u8 n <= 18, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A118423_rec = 0;
static uint64_t A118423_nrec = 0;

static void A118423_scan(uint64_t N)
{
    uint32_t *c = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
    uint64_t *r = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)N + 1));
    uint64_t cnt = 0, best = 0;
    if (!c || !r) { free(c); free(r); return; }
    for (uint64_t x = 0; x * x <= N; x++)
    {
        for (uint64_t y = 0; x * x + 4 * y * y <= N; y++)
        {
            uint32_t mult = (x ? 2 : 1) * (y ? 2 : 1);
            c[x * x + 4 * y * y] += mult;
        }
    }
    for (uint64_t m = 1; m <= N; m++)
    {
        uint64_t s = 0;
        for (uint64_t t = 0; t * (t + 1) / 2 <= m; t++)
            s += c[m - t * (t + 1) / 2];
        s *= 2;
        if (s > best)
        {
            best = s;
            r[cnt++] = m;
        }
    }
    free(c);
    free(A118423_rec);
    A118423_rec = r;
    A118423_nrec = cnt;
}

seq_t a(idx_t n)
{
    static uint64_t N = 1024;
    if (n == 0) return 0;
    while (A118423_nrec < (uint64_t)n || A118423_rec == 0)
    {
        A118423_scan(N);
        if (A118423_nrec >= (uint64_t)n) break;
        N *= 2;
    }
    return (seq_t)A118423_rec[n - 1];
}
