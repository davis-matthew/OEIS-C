/*
 * A345377  Number of terms m <= n, where m is a term in A006190.
 * https://oeis.org/A345377
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = number of k >= 0 with A006190(k) <= n, where A006190(k) =
 *            3*A006190(k-1) + A006190(k-2), A006190(0) = 0, A006190(1) = 1
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned __int128 p = 0, c = 1;
    unsigned __int128 lim = (unsigned __int128)n;
    idx_t count = 0;
    while (p <= lim) {
        count++;
        unsigned __int128 nx = 3 * c + p;
        p = c;
        c = nx;
    }
    return (seq_t)count;
}
