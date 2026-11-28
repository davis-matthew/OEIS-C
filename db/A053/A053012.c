/*
 * A053012  Platonic numbers: a(n) is a tetrahedral (A000292), cube (A000578),
 *          octahedral (A005900), dodecahedral (A006566) or icosahedral
 *          (A006564) number.
 * https://oeis.org/A053012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nice, nonn
 * Formula:   a(n) = n-th smallest positive number that is tetrahedral
 *            m(m+1)(m+2)/6, cube m^3, octahedral m(2m^2+1)/3 or icosahedral
 *            m(5m^2-5m+2)/2 (dodecahedral numbers are all tetrahedral);
 *            computed by a 4-way merge with duplicates removed
 * Range:     u8 n <= 25, u16 n <= 185, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A053012_binom3(seq_t m) {
    if (m < 3) return 0;
    seq_t x = m, y = m - 1, z = m - 2;
    if (x % 2 == 0) x /= 2; else if (y % 2 == 0) y /= 2; else z /= 2;
    if (x % 3 == 0) x /= 3; else if (y % 3 == 0) y /= 3; else z /= 3;
    return x * y * z;
}

static seq_t A053012_val(int k, seq_t m) {
    switch (k) {
    case 0: return A053012_binom3(m + 2);
    case 1: return m * m * m;
    case 2: return A053012_binom3(m + 2) + 2 * A053012_binom3(m + 1) + A053012_binom3(m);
    default: {
        seq_t x = m, y = m - 1;
        if (x % 2 == 0) x /= 2; else y /= 2;
        return m * (5 * x * y + 1);
    }
    }
}

seq_t a(idx_t n) {
    seq_t idx[4], cur[4];
    seq_t maxv = ~(seq_t)0;
    int k;
    idx_t count = 0;
    for (k = 0; k < 4; k++) {
        idx[k] = 1;
        cur[k] = A053012_val(k, idx[k]);
    }
    for (;;) {
        seq_t mn = cur[0];
        for (k = 1; k < 4; k++) if (cur[k] < mn) mn = cur[k];
        count++;
        if (count >= n) return mn;
        for (k = 0; k < 4; k++) {
            if (cur[k] == mn) {
                idx[k]++;
                seq_t nv = A053012_val(k, idx[k]);
                if (nv <= cur[k]) nv = maxv; /* overflow saturation */
                cur[k] = nv;
            }
        }
    }
}
