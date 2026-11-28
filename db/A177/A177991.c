/*
 * A177991  Triangle read by rows, A070909 * A177990.
 * https://oeis.org/A177991
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T = A070909 * A177990 as lower triangular matrices; T(i,k) =
 *            Sum_{j=k..i} A070909(i,j)*A177990(j,k), where A070909 row i is
 *            Rule 28 CA state i from a single 1
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    /* find row i and column k */
    idx_t i = 0;
    while ((seq_t)(i + 1) * ((seq_t)(i + 1) + 1) / 2 <= (seq_t)n) i++;
    idx_t k = n - (idx_t)((seq_t)i * ((seq_t)i + 1) / 2);

    size_t len = (size_t)i + 2;
    unsigned char *cur = (unsigned char *)calloc(len, 1);
    unsigned char *nxt = (unsigned char *)calloc(len, 1);
    cur[0] = 1;
    size_t cl = 1;
    for (idx_t r = 0; r < i; r++) {
        size_t nl = cl + 1;
        for (size_t j = 0; j < nl; j++) {
            int l = (j > 0 && j - 1 < cl) ? cur[j - 1] : 0;
            int c = (j < cl) ? cur[j] : 0;
            int rr = (j + 1 < cl) ? cur[j + 1] : 0;
            int pat = (l << 2) | (c << 1) | rr;
            nxt[j] = (pat == 4 || pat == 3 || pat == 2) ? 1 : 0;
        }
        unsigned char *t = cur; cur = nxt; nxt = t;
        cl = nl;
    }

    seq_t sum = 0;
    for (idx_t j = k; j <= i; j++) {
        if (!cur[j]) continue;
        int b;
        if (j == 0) b = (k == 0);
        else if (k == 0) b = 0;
        else if (k & 1) b = 1;
        else b = (k == j);
        if (b) sum += 1;
    }
    free(cur);
    free(nxt);
    return sum;
}
