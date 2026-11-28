/*
 * A171378  a(n) = (n+1)^2 - A006046(n+1).
 * https://oeis.org/A171378
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (n+1)^2 - A006046(n+1), where A006046(0)=0, A006046(1)=1,
 *            A006046(2k)=3*A006046(k),
 *            A006046(2k+1)=2*A006046(k)+A006046(k+1)
 * Range:     u8 n <= 17, u16 n <= 267, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A006046_a(idx_t m) {
    seq_t x = 0, y = 1; /* (f(k), f(k+1)) with k = 0 */
    int i;
    for (i = 63; i >= 0; i--) {
        int b = (int)((m >> i) & 1);
        seq_t nx, ny;
        if (b == 0) {
            nx = 3 * x;
            ny = 2 * x + y;
        } else {
            nx = 2 * x + y;
            ny = 3 * y;
        }
        x = nx;
        y = ny;
    }
    return x;
}

seq_t a(idx_t n) {
    idx_t m = n + 1;
    seq_t sm = (seq_t)m;
    return sm * sm - A006046_a(m);
}
