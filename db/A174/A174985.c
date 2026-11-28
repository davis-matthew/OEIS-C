/*
 * A174985  Start with n, iterate the map k -> A167507(k) until we reach 3, 4,
 *          5 or 6; a(n) = number of steps required.
 * https://oeis.org/A174985
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, word
 * Formula:   a(n) = number of terms in the trajectory of n-1 under k ->
 *            A167507(k), up to and including the first term in {3,4,5,6}
 *            (counted by direct iteration)
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static const int A174985_unit_len[20] = {
    4, 2, 4, 5, 6, 4, 3, 4, 4, 4, 3, 4, 5, 6, 8, 6, 5, 7, 7, 7
};

static const int A174985_tens_len[10] = {
    0, 0, 5, 6, 8, 9, 8, 0, 0, 0
};

static int A174985_french_len(idx_t n) {
    if (n == 0) return 4;
    if (n < 20) return A174985_unit_len[n];

    if (n < 100) {
        int tens = (int)(n / 10);
        int rem = (int)(n % 10);

        if (tens == 7) {                 /* soixante-dix .. soixante-dix-neuf */
            int r = (int)(n - 60);       /* 10..19 */
            int base = 8;                /* soixante */
            if (r == 11) return base + 2 + A174985_unit_len[11]; /* et onze */
            return base + A174985_unit_len[r];
        }
        if (tens == 9) {                 /* quatre-vingt-dix .. quatre-vingt-dix-neuf */
            int r = (int)(n - 80);       /* 10..19 */
            int base = 11;               /* quatrevingt */
            return base + A174985_unit_len[r];
        }
        if (tens == 8) {
            int r = (int)(n - 80);
            int base = 11;
            if (r == 0) return base + 1; /* quatre-vingts */
            return base + A174985_unit_len[r];
        }
        if (rem == 0) return A174985_tens_len[tens];
        if (rem == 1) return A174985_tens_len[tens] + 2 + A174985_unit_len[1]; /* et un */
        return A174985_tens_len[tens] + A174985_unit_len[rem];
    }

    if (n < 1000) {
        int hundreds = (int)(n / 100);
        int rem = (int)(n % 100);
        int len;
        if (hundreds == 1) len = 4;      /* cent */
        else len = A174985_unit_len[hundreds] + (rem == 0 ? 5 : 4);
        if (rem > 0) len += A174985_french_len((idx_t)rem);
        return len;
    }

    {
        idx_t thousands = n / 1000;
        idx_t rem = n % 1000;
        int len;
        if (thousands == 1) len = 5;     /* mille */
        else len = A174985_french_len(thousands) + 5;
        if (rem > 0) len += A174985_french_len(rem);
        return len;
    }
}

seq_t a(idx_t n) {
    idx_t m = n - 1;
    long long c = 1;
    while (!(m >= 3 && m <= 6)) {
        m = (idx_t)A174985_french_len(m);
        c++;
    }
    return (seq_t)c;
}
