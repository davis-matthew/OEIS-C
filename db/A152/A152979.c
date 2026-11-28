/*
 * A152979  Records in A152978.
 * https://oeis.org/A152979
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th strict record value of A152980, where A152980(k) =
 *            [x^k] (1+x)*Prod_{j>=1} (1 + x^(2^j-1) + 2*x^(2^j)); computed by
 *            expanding the product up to degree N (doubling N until n records
 *            are found) and scanning for records
 * Range:     u8 n <= 24, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t N = 64;
    for (;;) {
        seq_t *c = mem_new(seq_t, (size_t)N + 1);
        if (!c) return (seq_t)0;
        c[0] = (seq_t)1;
        /* factor (1 + x) */
        for (idx_t i = N; i >= 1; --i) c[i] = c[i] + c[i - 1];
        /* factors (1 + x^(m-1) + 2 x^m), m = 2^j */
        for (idx_t m = 2; m - 1 <= N; m <<= 1) {
            for (idx_t i = N + 1; i-- > 0; ) {
                seq_t v = c[i];
                if (i >= m - 1) v = v + c[i - (m - 1)];
                if (i >= m) v = v + (seq_t)2 * c[i - m];
                c[i] = v;
            }
        }
        /* scan for strict records */
        seq_t best = c[0];
        idx_t count = 1;
        seq_t res = best;
        bool found = (count >= n);
        for (idx_t i = 1; i <= N && !found; ++i) {
            if (c[i] > best) {
                best = c[i];
                count++;
                if (count == n) { res = best; found = true; }
            }
        }
        mem_free(c);
        if (found) return res;
        N <<= 1;
    }
}
