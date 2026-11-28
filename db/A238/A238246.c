/*
 * A238246  Numbers m such that A072219(m) = 3.
 * https://oeis.org/A238246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number of the form 2^a - 2^b + 2^c with a>b>c>=0
 *            (numbers with exactly 3 terms in A072219); a(1)=3. Values with
 *            top exponent a number C(a,2) and lie in (2^(a-1), 2^a). Within a
 *            block they are ordered by b descending, then c ascending
 * Range:     u8 n <= 84, u16 n <= 680, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    idx_t k = n - 1;
    unsigned e = 2;
    for (;;) {
        idx_t cnt = (idx_t)e * (e - 1) / 2;
        if (k < cnt)
            break;
        k -= cnt;
        e++;
    }
    unsigned b = e - 1;
    while (k >= (idx_t)b) {
        k -= b;
        b--;
    }
    unsigned c = (unsigned)k;
    seq_t one = 1;
    return (one << e) - (one << b) + (one << c);
}
