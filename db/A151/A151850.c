/*
 * A151850  If A151849 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151850
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A151849(n) + A151849(n+1), where A151849(0)=1,
 *            A151849(1)=1, A151849(2)=2, and for n>=3 with n=2^i+j, 0<=j<2^i:
 *            A151849(n) = A151849(j)+A151849(j+1), plus 1 if j=2^i-1
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 74 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n + 1;
    idx_t len = m + 3;
    seq_t *v = mem_new(seq_t, len);
    v[0] = (seq_t)1;
    v[1] = (seq_t)1;
    v[2] = (seq_t)2;
    idx_t pw = 2;                 /* largest power of 2 <= idx */
    for (idx_t idx = 3; idx <= m; ++idx) {
        if ((pw << 1) <= idx) pw <<= 1;
        idx_t j = idx - pw;
        seq_t s = v[j] + v[j + 1];
        if (j == pw - 1) s += (seq_t)1;
        v[idx] = s;
    }
    seq_t r = v[n] + v[n + 1];
    mem_free(v);
    return r;
}
