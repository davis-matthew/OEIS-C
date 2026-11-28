/*
 * A360851  Array read by antidiagonals: T(m,n) is the number of induced paths
 *          in the rook graph K_m X K_n.
 * https://oeis.org/A360851
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(m,n) = -mn + Sum_{j=1..min(m,n)} j!^2 C(m,j) C(n,j) (1 + (m+n)/2 - j)
 * Range:     u8 n <= 17, u16 n <= 48, u32 n <= 112, u64 n <= 311,
 *            u128 n <= 799, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(int64_t ni, int64_t ki)
{
    if (ni < 0 || ki < 0 || ki > ni) return 0;
    uint64_t n = (uint64_t)ni, k = (uint64_t)ki;
    if (n > R || !PC) {
        uint64_t NR = R ? R : 64;
        while (NR < n) NR *= 2;
        mem_free(PC);
        PC = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t i = 0; i <= NR; i++) {
            PC[i * (NR + 1)] = 1;
            for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
        }
        R = NR;
    }
    return PC[n * (R + 1) + k];
}

/* Sum_{j=1..min(m,n)} j!^2 C(m,j) C(n,j) (1 + (m+n)/2 - j): the j = 1 term is
   m n (m+n)/2 (m n (m+n) is even), the others carry j!^2/2 (products only) */
static seq_t T850(uint64_t m, uint64_t n)
{
    unsigned __int128 mn = (unsigned __int128)m * n * (m + n);
    seq_t s = (seq_t)(mn / 2);
    for (uint64_t j = 2; j <= (m < n ? m : n); j++) {
        seq_t f = 1;
        for (uint64_t i = 2; i <= j; i++) f *= (seq_t)i;
        f *= f;                                                        /* j!^2 */
        uint64_t w = 2 + m + n - 2 * j;                                /* 2 (1 + (m+n)/2 - j) */
        seq_t h = 1;
        for (uint64_t i = 3; i <= j; i++) h *= (seq_t)i;               /* j!/2 */
        seq_t g = 1;
        for (uint64_t i = 2; i <= j; i++) g *= (seq_t)i;               /* j! */
        s += h * g * C((int64_t)m, (int64_t)j) * C((int64_t)n, (int64_t)j) * (seq_t)w;
        (void)f;
    }
    return s;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t m = N - d * (d - 1) / 2, n = d + 1 - m;    /* T is symmetric, m, n >= 1 */
    return T850(m, n) - (seq_t)m * (seq_t)n;
}
