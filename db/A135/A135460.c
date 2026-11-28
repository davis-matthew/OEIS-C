/*
 * A135460  Erroneous version of A005251.
 * https://oeis.org/A135460
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A005251(n+2) for n != 7, 8; a(7) = 616, a(8) = 37 (the
 *            erroneous entries). A005251: a(n) = a(n-1) + a(n-2) + a(n-4),
 *            a(0)=0, a(1)=a(2)=a(3)=1
 * Range:     i8 n <= 6, i16 n <= 12, i32 n <= 12, i64 n <= 12, i128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A005251_a(idx_t n) {
    seq_t w, x, y, z, t;
    idx_t i;

    if (n == 0) return (seq_t)0;
    if (n < 4) return (seq_t)1;

    w = (seq_t)0;
    x = (seq_t)1;
    y = (seq_t)1;
    z = (seq_t)1;
    for (i = 4; i <= n; i++) {
        t = z + y + w;
        w = x;
        x = y;
        y = z;
        z = t;
    }
    return z;
}

seq_t a(idx_t n) {
    if (n == 7) return (seq_t)616;
    if (n == 8) return (seq_t)37;
    return A005251_a(n + 2);
}
