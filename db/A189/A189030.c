/*
 * A189030  Positions of 1 in A189028; complement of A189029.
 * https://oeis.org/A189030
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A189028; A189028: b(1)=0,
 *            b(k)=b((k+4)/5) if k==1 (mod 5), else b(k)=1-b(k-floor((k+4)/5))
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *A189030_pos = NULL;
static idx_t A189030_cnt = 0;
static idx_t A189030_lim = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (n > A189030_cnt) {
        idx_t lim = A189030_lim ? A189030_lim * 2 : 256;
        unsigned char *b = (unsigned char *)malloc((size_t)lim + 1);
        idx_t *p = (idx_t *)malloc(sizeof(idx_t) * ((size_t)lim + 1));
        if (!b || !p) abort();
        idx_t c = 0;
        b[0] = 0;
        b[1] = 0;
        for (idx_t i = 2; i <= lim; ++i) {
            if (i % 5 == 1)
                b[i] = b[(i + 4) / 5];
            else
                b[i] = (unsigned char)(1 - b[i - (i + 4) / 5]);
            if (b[i]) p[c++] = i;
        }
        free(b);
        free(A189030_pos);
        A189030_pos = p;
        A189030_cnt = c;
        A189030_lim = lim;
    }
    return (seq_t)A189030_pos[n - 1];
}
