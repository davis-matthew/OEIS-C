/*
 * A030345  a(n)=least k such that base 3 representation of n begins at s(k),
 *          where s=A030341.
 * https://oeis.org/A030345
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-3 digits of n (most
 *            significant first) occur in s starting at s(k), where s =
 *            A030341 (base-3 digits of 0,1,2,... each written
 *            least-significant digit first, concatenated); computed by
 *            streaming s and searching
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    int d[70];
    int win[70];
    int L = 0;
    {
        int tmp[70];
        idx_t t = n;
        while (t) { tmp[L++] = (int)(t % 3); t /= 3; }
        if (L == 0) { tmp[L++] = 0; }
        for (int i = 0; i < L; ++i) d[i] = tmp[L - 1 - i];
    }
    idx_t pos = 0;
    for (idx_t m = 0;; ++m)
    {
        idx_t t = m;
        int first = 1;
        while (first || t)
        {
            first = 0;
            int dg = (int)(t % 3);
            t /= 3;
            win[pos % (idx_t)L] = dg;
            ++pos;
            if (pos >= (idx_t)L)
            {
                int ok = 1;
                for (int i = 0; i < L; ++i)
                {
                    if (win[(pos - (idx_t)L + (idx_t)i) % (idx_t)L] != d[i]) { ok = 0; break; }
                }
                if (ok) return (seq_t)(pos - (idx_t)L);
            }
        }
    }
}
