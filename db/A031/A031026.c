/*
 * A031026  a(n)=least k such that the base 7 representation of n begins at
 *          s(k), where s=A031018.
 * https://oeis.org/A031026
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-7 digits of n appear in the
 *            digit string of A031018 (odd numbers in base 7, concatenated)
 *            starting at position k; computed by searching numbers by digit
 *            length
 * Range:     u8 n <= 41, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t
A031026_a(idx_t n)
{
    int dn[64];
    int L = 0;
    {
        int tmp[64];
        idx_t x = n;
        int k = 0;
        while (x > 0) {
            tmp[k++] = (int)(x % 7);
            x /= 7;
        }
        for (int i = 0; i < k; i++)
            dn[i] = tmp[k - 1 - i];
        L = k;
    }
    if (L == 0)
        return (seq_t)0;

    seq_t lo = 1;           /* 7^(ell-1) */
    seq_t start = 1;        /* position of first odd number with ell digits */
    for (int ell = 1; ell <= L + 1; ell++) {
        seq_t hi = lo * 7;
        seq_t cnt = hi / 2 - lo / 2;
        for (seq_t i = 0; i < cnt; i++) {
            seq_t m = lo + 2 * i;
            unsigned char buf[192];
            int len = 0;
            seq_t cur = m;
            while (len < ell + L) {
                int tmp[64];
                int k = 0;
                seq_t x = cur;
                while (x > 0) {
                    tmp[k++] = (int)(x % 7);
                    x /= 7;
                }
                for (int q = k - 1; q >= 0; q--)
                    buf[len++] = (unsigned char)tmp[q];
                cur += 2;
            }
            for (int j = 0; j < ell; j++) {
                if (buf[j] != dn[0])
                    continue;
                bool ok = true;
                for (int q = 1; q < L; q++) {
                    if (buf[j + q] != dn[q]) {
                        ok = false;
                        break;
                    }
                }
                if (ok)
                    return start + i * (seq_t)ell + (seq_t)j;
            }
        }
        start += cnt * (seq_t)ell;
        lo = hi;
    }
    return (seq_t)0;
}

seq_t a(idx_t n)
{
    return A031026_a(n);
}
