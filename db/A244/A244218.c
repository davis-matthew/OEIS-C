/*
 * A244218  The ending points of runs of consecutive terms with the same
 *          parity in A014418 (n represented in Greedy Catalan Base).
 * https://oeis.org/A244218
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the (n+1)-th m >= 0 with A014418(m+1) !=
 *            A014418(m) (mod 2); equivalently a(0) = 0, a(n) = A244226(n) +
 *            a(n-1). Computed by scanning parities
 * Range:     u8 n <= 217, u16 n <= 4120, u32 n <= 4120, u64 n <= 4120,
 *            u128 n <= 4120, big any n
 * Validated: full, pass, 4121 terms through n = 4120 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A244218_par(uint64_t m)
{
    uint64_t r = m;
    while (r >= 2) {
        /* largest Catalan number <= r */
        uint64_t c = 2, k = 2; /* C_2 = 2 */
        for (;;) {
            uint64_t nx = c * (2 * (2 * k + 1)) / (k + 2);
            if (nx > r) break;
            c = nx;
            k++;
        }
        r -= c;
    }
    return (int)r;
}

seq_t a(idx_t n)
{
    static idx_t *pos = NULL;
    static idx_t cnt = 0, cap = 0;
    static idx_t scan = 0;

    while (cnt <= n) {
        if (A244218_par((uint64_t)scan) != A244218_par((uint64_t)scan + 1)) {
            if (cnt >= cap) {
                cap = cap ? cap * 2 : 1024;
                pos = (idx_t *)realloc(pos, (size_t)cap * sizeof(idx_t));
            }
            pos[cnt++] = scan;
        }
        scan++;
    }
    return (seq_t)pos[n];
}
