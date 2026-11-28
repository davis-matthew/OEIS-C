/*
 * A262612  Triangle read by rows T(n,k) in which column k lists the partial
 *          sums of the k-th column of triangle A236104.
 * https://oeis.org/A262612
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = Sum_{r=k(k+1)/2..n} A236104(r,k); with d=n-k(k+1)/2,
 *            q=floor(d/k): T(n,k) = k*q(q+1)(2q+1)/6 + (d mod k + 1)*(q+1)^2.
 *            Row n has length A003056(n)
 * Range:     u8 n <= 17, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t L = 1;
    idx_t cum = 0;
    while (1) {
        while ((L + 1) * (L + 2) / 2 <= r)
            ++L;
        if (cum + L >= n)
            break;
        cum += L;
        ++r;
    }
    idx_t k = n - cum;
    idx_t d = r - k * (k + 1) / 2;
    idx_t q = d / k;
    idx_t rem = d % k + 1;
    seq_t Q = (seq_t)q;
    seq_t full = (seq_t)k * (Q * (Q + 1) * (2 * Q + 1) / 6);
    seq_t part = (seq_t)rem * (Q + 1) * (Q + 1);
    return full + part;
}
