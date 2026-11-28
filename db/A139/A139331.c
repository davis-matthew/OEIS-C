/*
 * A139331  Triangle read by rows: ConvOffsStoT transform of A103505.
 * https://oeis.org/A139331
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = prod_{j=1..k} c(r-k+j) / c(j), where c(j) = s(j-1) and
 *            s is A103505 (n*(n-1), with s(0) = s(1) = 1) with the term 42
 *            left out, so c = 1, 1, 2, 6, 12, 20, 30, 56, 72, 90, ... This
 *            matches the OEIS data: row 7 has T(7,1) = 30 and row 8 has
 *            T(8,1) = 56. Then a(n) = T(r,k) with n = r*(r+1)/2...
 * Range:     u8 n <= 23, u16 n <= 48, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A103505_a(idx_t n)
{
    if (n < 2)
        return 1;
    seq_t nn = n;
    return nn * (nn - 1);
}

/* the sequence actually used by the OEIS data: A103505 with 42 omitted */
static seq_t A139331_c(idx_t j)
{
    /* j >= 1 */
    idx_t i = j - 1;          /* index into s */
    if (i >= 7)
        i++;                  /* skip A103505(7) = 42 */
    return A103505_a(i);
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (n >= r + 1) {
        n -= r + 1;
        r++;
    }
    idx_t k = n;
    if (r - k < k)
        k = r - k;
    seq_t res = 1;
    for (idx_t j = 1; j <= k; j++) {
        seq_t num = A139331_c(r - k + j);
        seq_t den = A139331_c(j);
        seq_t g = gcd(res, den);
        res /= g;
        den /= g;
        g = gcd(num, den);
        num /= g;
        den /= g;
        res = res * num / den;
    }
    return res;
}
