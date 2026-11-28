/*
 * A024954  a(n) = s(n+3)/6, where s is A024953.
 * https://oeis.org/A024954
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/6 with s = A024953, i.e. s(k) =
 *            Sum_{i=1..floor((k+2)/4)} s(2i-1)*s(k-2i+1), s(1)=s(2)=1,
 *            s(3)=6. Writing t(m)=s(m)/6 for m>=3 (t(3)=1, a(n)=t(n+3)) gives
 *            t(k) = t(k-1) + Sum_{i=2..floor((k+2)/4)} 6*t(2i-1)*t(k-2i+1),
 *            t(3)=1, which avoids overflow from the extra factor of 6
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 25, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n + 3;
    seq_t *t = mem_new(seq_t, (size_t)m + 2);
    t[3] = 1;
    for (idx_t k = 4; k <= m; ++k) {
        seq_t sum = t[k - 1];
        idx_t bound = (k + 2) / 4;
        for (idx_t i = 2; i <= bound; ++i) {
            idx_t left = 2 * i - 1;
            idx_t right = k - 2 * i + 1;
            if (right <= 2) {
                sum += t[left];
            } else {
                sum += (seq_t)6 * t[left] * t[right];
            }
        }
        t[k] = sum;
    }
    seq_t r = t[m];
    mem_free(t);
    return r;
}
