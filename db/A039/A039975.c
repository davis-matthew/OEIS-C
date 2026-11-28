/*
 * A039975  An example of a d-perfect sequence: a(n) = A006318(n-1) mod 3.
 * https://oeis.org/A039975
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A006318(n-1) mod 3, with A006318(m) = A006318(m-1) +
 *            Sum_{k=0..m-1} A006318(k)*A006318(m-1-k), A006318(0) = 1;
 *            computed entirely mod 3
 * Range:     u8 n <= 11000, u16 n <= 11000, u32 n <= 11000, u64 n <= 11000,
 *            u128 n <= 11000, big any n
 * Validated: full, pass, 11000 terms through n = 11000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static unsigned char *A039975_c = 0;
static idx_t A039975_cnt = 0;   /* number of valid entries */
static idx_t A039975_cap = 0;

seq_t a(idx_t n) {
    idx_t m = n - 1;
    if (A039975_cap < m + 1) {
        idx_t nc = (m + 1) * 2 + 16;
        A039975_c = (unsigned char *)realloc(A039975_c, (size_t)nc);
        A039975_cap = nc;
    }
    if (A039975_cnt == 0) {
        A039975_c[0] = 1;
        A039975_cnt = 1;
    }
    while (A039975_cnt <= m) {
        idx_t i = A039975_cnt;
        unsigned long long s = A039975_c[i - 1];
        for (idx_t k = 0; k < i; k++)
            s += (unsigned)(A039975_c[k] * A039975_c[i - 1 - k]);
        A039975_c[i] = (unsigned char)(s % 3);
        A039975_cnt++;
    }
    return (seq_t)A039975_c[m];
}
