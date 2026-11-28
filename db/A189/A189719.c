/*
 * A189719  Positions of 0 in A189718; complement of A189720.
 * https://oeis.org/A189719
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + (n-th number m >= 0 with an even count of nonzero
 *            base-3 digits), i.e. positions of 0 in A189718 (1-indexed);
 *            found by digit-by-digit descent using E_k = (3^k + (-1)^k)/2
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A189719_u128;

static A189719_u128 A189719_E(unsigned j, const A189719_u128 *pw) {
    if (j % 2 == 0) return (pw[j] + 1) / 2;
    return (pw[j] - 1) / 2;
}

seq_t a(idx_t n) {
    A189719_u128 pw[48];
    unsigned i;
    pw[0] = 1;
    for (i = 1; i < 48; i++) pw[i] = pw[i - 1] * 3;

    A189719_u128 r = (A189719_u128)n;
    unsigned k = 0;
    while (A189719_E(k, pw) < r) k++;

    unsigned t = 0;
    A189719_u128 m = 0;
    for (int j = (int)k - 1; j >= 0; j--) {
        unsigned d;
        unsigned q = t;
        for (d = 0; d < 3; d++) {
            q = t ^ (d != 0 ? 1u : 0u);
            A189719_u128 e = A189719_E((unsigned)j, pw);
            A189719_u128 cnt = (q == 0) ? e : pw[j] - e;
            if (r <= cnt) break;
            r -= cnt;
        }
        if (d == 3) d = 2;
        m = m * 3 + d;
        t = q;
    }
    return (seq_t)(m + 1);
}
