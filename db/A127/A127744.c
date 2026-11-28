/*
 * A127744  a(n) = A121265(n) - A121295(n).
 * https://oeis.org/A127744
 *
 * Offset:    10    (a(10) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A121265(n) - A121295(n), where A121265(10) = 10 and
 *            A121265(n) = (decimal digits of A121265(n-1)) read in base n;
 *            A121295(10) = 10 and A121295(n) = (decimal digits of n) read in
 *            base A121295(n-1)
 * Range:     u8 n <= 18, u16 n <= 21, u32 n <= 23, u64 n <= 26, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *A = NULL;
    static seq_t *B = NULL;
    static idx_t have = 0;   /* values valid for indices 10..have (0 = none) */
    static idx_t cap = 0;

    if (n < 10)
        return (seq_t)0;

    if (n >= cap) {
        idx_t nc = n + 1;
        seq_t *ta = mem_resize(seq_t, A, nc);
        if (!ta) return (seq_t)0;
        A = ta;
        seq_t *tb = mem_resize(seq_t, B, nc);
        if (!tb) return (seq_t)0;
        B = tb;
        cap = nc;
    }

    if (have == 0) {
        A[10] = (seq_t)10;
        B[10] = (seq_t)10;
        have = 10;
    }

    for (idx_t cur = have + 1; cur <= n; ++cur) {
        /* A121265: decimal digits of A[cur-1] read in base cur */
        {
            seq_t prev = A[cur - 1];
            seq_t res = (seq_t)0;
            seq_t pw = (seq_t)1;
            seq_t bs = (seq_t)cur;
            while (prev > (seq_t)0) {
                seq_t d = prev % (seq_t)10;
                res = res + d * pw;
                pw = pw * bs;
                prev = prev / (seq_t)10;
            }
            A[cur] = res;
        }
        /* A121295: decimal digits of cur read in base B[cur-1] */
        {
            seq_t bs = B[cur - 1];
            seq_t res = (seq_t)0;
            seq_t pw = (seq_t)1;
            idx_t t = cur;
            while (t > 0) {
                unsigned d = (unsigned)(t % 10);
                res = res + pw * (seq_t)d;
                pw = pw * bs;
                t /= 10;
            }
            B[cur] = res;
        }
        have = cur;
    }

    return A[n] - B[n];
}
