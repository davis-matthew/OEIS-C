/*
 * A138054  Levels of substitution A059832 taken as polynomials p(x,n)]and
 *          coefficients of the differential polynomials returned as q(x,n) =
 *          dp(x,n)dx coefficients (first three zeros omitted).
 * https://oeis.org/A138054
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, uned, tabf
 * Formula:   row k>=3 of A059832 (rows R0=1,R1=2,R2=3, R_k = R_{k-3} R_{k-2}
 *            R_{k-1}) gives p(x)=Sum_{j>=0} R_k[j]*x^j; a(n) lists the
 *            coefficients j*R_k[j], j=1..len(R_k)-1, row after row
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A138054_row_value(int k, uint64_t pos, const uint64_t *len)
{
    for (;;) {
        if (k <= 2) return (seq_t)(k + 1);
        if (pos < len[k-3]) { k -= 3; continue; }
        pos -= len[k-3];
        if (pos < len[k-2]) { k -= 2; continue; }
        pos -= len[k-2];
        k -= 1;
    }
}

seq_t a(idx_t n)
{
    uint64_t len[80];
    len[0] = len[1] = len[2] = 1;
    for (int i = 3; i < 80; i++) len[i] = len[i-1] + len[i-2] + len[i-3];
    uint64_t rem = n - 1;   /* 0-based index among terms */
    int k = 3;
    while (rem >= len[k] - 1) {
        rem -= len[k] - 1;
        k++;
    }
    uint64_t j = rem + 1;
    return (seq_t)j * A138054_row_value(k, j, len);
}
