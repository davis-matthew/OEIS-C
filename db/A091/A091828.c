/*
 * A091828  a(n) = n - 2*valuation(A000254(n),3).
 * https://oeis.org/A091828
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = n - 2*valuation(A000254(n),3), with A000254(n) =
 *            n*A000254(n-1) + (n-1)!, A000254(0) = 0. Computed directly for n
 *            <= 23; for n > 23 (i.e. n = 3m+r, m > 7) uses a(3m) = a(m)+2,
 *            a(3m+1) = a(m)+3, a(3m+2) = a(m)+4
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned long long A091828_base(unsigned long long n)
{
    unsigned __int128 r = 0, f = 1;
    unsigned long long k, v = 0;
    for (k = 1; k <= n; k++) {
        r = r * k + f;
        f = f * k;
    }
    while (r != 0 && r % 3 == 0) {
        r /= 3;
        v++;
    }
    return n - 2 * v;
}

seq_t a(idx_t n)
{
    unsigned long long add = 0;
    unsigned long long m = (unsigned long long)n;
    while (m > 23) {
        unsigned long long r = m % 3;
        add += r + 2;
        m /= 3;
    }
    return (seq_t)(A091828_base(m) + add);
}
