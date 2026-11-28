/*
 * A203952  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of A203949.
 * https://oeis.org/A203952
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabf, sign
 * Formula:   row r (r >= 1) holds the coefficients of det(M_r - x*I),
 *            constant term first, where M_r is the r-th principal submatrix
 *            of the self-fusion matrix. M_r splits into blocks by index
 *            residue mod 4, and each block is a min(i,j) matrix. So the
 *            polynomial is a product of characteristic polynomials of mi...
 * Range:     i8 n <= 38, i16 n <= 59, i32 n <= 59, i64 n <= 59, i128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

/* characteristic polynomial det(xI - A) of the m x m matrix A = min(a,b),
   low-first, length m+1 */
static void A203952_minmat_charpoly(long long m, seq_t *out)
{
    long long len = m + 1;
    seq_t *P2 = mem_new(seq_t, len); /* D_{k-2} */
    seq_t *P1 = mem_new(seq_t, len); /* D_{k-1} */
    seq_t *C  = mem_new(seq_t, len);
    P1[0] = 1;                       /* D_0 = 1, D_{-1} = 0 */
    for (long long k = 1; k <= m; k++) {
        long long aco = (k < m) ? 2 : 1;
        for (long long j = 0; j < len; j++) {
            seq_t v = -P1[j];
            if (j >= 1)
                v += P1[j - 1] * (seq_t)aco;
            if (j >= 2)
                v -= P2[j - 2];
            C[j] = v;
        }
        seq_t *t = P2;
        P2 = P1;
        P1 = C;
        C = t;
    }
    for (long long j = 0; j < len; j++)
        out[j] = P1[j];
    mem_free(P2);
    mem_free(P1);
    mem_free(C);
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    long long r = 1;
    long long start = 1;
    while ((long long)n >= start + r + 1) {
        start += r + 1;
        r++;
    }
    long long k = (long long)n - start; /* 0..r */

    seq_t *res = mem_new(seq_t, r + 1);
    seq_t *tmp = mem_new(seq_t, r + 1);
    seq_t *blk = mem_new(seq_t, r + 1);
    res[0] = 1;
    long long deg = 0;
    for (long long c = 1; c <= 4; c++) {
        long long m = (r >= c) ? (r - c) / 4 + 1 : 0;
        if (m == 0)
            continue;
        A203952_minmat_charpoly(m, blk);
        for (long long j = 0; j <= deg + m; j++)
            tmp[j] = 0;
        for (long long i = 0; i <= deg; i++)
            for (long long j = 0; j <= m; j++)
                tmp[i + j] += res[i] * blk[j];
        deg += m;
        for (long long j = 0; j <= deg; j++)
            res[j] = tmp[j];
    }
    /* res = det(xI - M) low-first; det(M - xI) = (-1)^r det(xI - M) */
    seq_t result = res[k];
    if (r & 1)
        result = -result;
    mem_free(res);
    mem_free(tmp);
    mem_free(blk);
    return result;
}
