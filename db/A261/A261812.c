/*
 * A261812  First differences of A098842.
 * https://oeis.org/A261812
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = A098842(n+1) - A098842(n), where A098842(m) = number of
 *            Fibonacci numbers (F(0)=0, F(1)=1, F(k)=F(k-1)+F(k-2)) with
 *            exactly m decimal digits; computed by exact big-decimal
 *            Fibonacci iteration
 * Range:     i8 n <= 136, i16 n <= 136, i32 n <= 136, i64 n <= 136,
 *            i128 n <= 136, big any n
 * Validated: partial, pass, 136 terms through n = 136 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern seq_t a(idx_t n)
{
    size_t L = (size_t)((n + 1) / 9) + 4;
    uint32_t *buf = (uint32_t *)calloc(3 * L, sizeof(uint32_t));
    uint32_t *x = buf, *y = buf + L, *z = buf + 2 * L;
    size_t lx = 1, ly = 1, lz;
    unsigned long long cn = 0, cn1 = 0;
    const uint32_t B = 1000000000u;
    x[0] = 0;
    y[0] = 1;
    for (;;) {
        /* digit count of x */
        idx_t d;
        uint32_t t = x[lx - 1];
        int td = 0;
        if (t == 0) td = 1;
        while (t > 0) { td++; t /= 10; }
        d = (idx_t)(lx - 1) * 9 + (idx_t)td;
        if (d > n + 1) break;
        if (d == n) cn++;
        else if (d == n + 1) cn1++;
        /* z = x + y */
        {
            size_t i, m = lx > ly ? lx : ly;
            uint32_t carry = 0;
            for (i = 0; i < m; i++) {
                uint32_t s = (i < lx ? x[i] : 0) + (i < ly ? y[i] : 0) + carry;
                if (s >= B) { s -= B; carry = 1; } else carry = 0;
                z[i] = s;
            }
            lz = m;
            if (carry) z[lz++] = 1;
        }
        {
            uint32_t *tmp = x;
            x = y; lx = ly;
            y = z; ly = lz;
            z = tmp;
        }
    }
    free(buf);
    return (seq_t)(long long)cn1 - (seq_t)(long long)cn;
}
