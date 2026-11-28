/*
 * A192129  a(n) is difference of indices of terms >= 9 in A187824.
 * https://oeis.org/A192129
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m(n+1) - m(n), where m(1) < m(2) < ... are the indices k
 *            >= 2 with A187824(k) >= 9, i.e. k mod j is in {0, 1, j-1} for
 *            all j = 1..9; found by a period-2520 residue scan
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A192129_elt(const idx_t *R, idx_t c, idx_t t) {
    return (t / c) * 2520 + R[t % c];
}

seq_t a(idx_t n) {
    idx_t R[2520];
    idx_t c = 0;
    for (idx_t r = 0; r < 2520; ++r) {
        int ok = 1;
        for (idx_t k = 2; k <= 9; ++k) {
            idx_t m = r % k;
            if (!(m == 0 || m == 1 || m == k - 1)) { ok = 0; break; }
        }
        if (ok) R[c++] = r;
    }
    /* Elements 0 and 1 (n = 0, 1) are excluded: A187824 starts at offset 2. */
    idx_t x = A192129_elt(R, c, n + 1);
    idx_t y = A192129_elt(R, c, n + 2);
    return (seq_t)(y - x);
}
