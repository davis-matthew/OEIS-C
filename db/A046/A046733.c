/*
 * A046733  Periods for divisibility of A000213 by n.
 * https://oeis.org/A046733
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- T(i) = A000213(i) mod n is purely periodic with period
 *            P; a(n) = least d | P such that some residue class t mod d has n
 *            | A000213(t + k*d) for all k >= 0 (a(n) = 1 if n never divides
 *            any term)
 * Range:     u8 n <= 14, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    uint64_t m = (uint64_t)n;
    uint64_t x, y, z, t;
    uint64_t P = 0;
    bool anyzero = false;

    /* pass 1: period of the (purely periodic) recurrence mod n */
    x = 1 % m; y = 1 % m; z = 1 % m;
    do {
        if (x == 0) anyzero = true;
        t = (x + y + z) % m;
        x = y; y = z; z = t;
        P++;
    } while (!(x == 1 % m && y == 1 % m && z == 1 % m));

    if (!anyzero) return (seq_t)1;

    unsigned char *zero = (unsigned char *)malloc((size_t)P);
    if (!zero) return (seq_t)1;

    /* pass 2: record zero positions in one period */
    x = 1 % m; y = 1 % m; z = 1 % m;
    for (uint64_t i = 0; i < P; i++) {
        zero[i] = (x == 0) ? 1 : 0;
        t = (x + y + z) % m;
        x = y; y = z; z = t;
    }

    uint64_t ans = P;
    for (uint64_t d = 1; d <= P; d++) {
        if (P % d != 0) continue;
        bool found = false;
        for (uint64_t s = 0; s < d && !found; s++) {
            if (!zero[s]) continue;
            bool ok = true;
            for (uint64_t i = s; i < P; i += d) {
                if (!zero[i]) { ok = false; break; }
            }
            if (ok) found = true;
        }
        if (found) { ans = d; break; }
    }
    free(zero);
    return (seq_t)ans;
}
