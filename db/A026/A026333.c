/*
 * A026333  a(n) = T(3n,n), where T is the array in A026323.
 * https://oeis.org/A026333
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(3n,n), where T(0,0)=1, T(0,1)=T(0,2)=0 and for m >= 1:
 *            * T(m,0)=1, T(m,k) = T(m-1,k-2) + T(m-1,k-1) + T(m-1,k) for 1 <=
 *            k <= m+2 * (terms outside row m-1 taken as 0), T(m,k)=0 for k >
 *            m+2. * Rows are truncated at length m+3, which is what makes
 *            this differ from * plain trinomial coeffici...
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 11, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *t = mem_new(seq_t, N + 3);
    size_t rows = 3 * N;
    size_t r, k, top;

    t[0] = 1; /* row 0: 1, 0, 0 */
    for (r = 0; r < rows; ++r) {
        /* build row r+1 from row r; row r+1 has entries up to k = r+3 */
        top = r + 3;
        if (top > N) top = N;
        for (k = top; k >= 2; --k)
            t[k] = t[k] + t[k - 1] + t[k - 2];
        if (N >= 1)
            t[1] = t[1] + t[0];
        t[0] = 1;
    }
    {
        seq_t res = t[N];
        mem_free(t);
        return res;
    }
}
