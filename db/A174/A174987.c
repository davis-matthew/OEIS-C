/*
 * A174987  Start with n, iterate the map k -> A167507(k) until we reach 3, 4,
 *          5 or 6; a(n) = which of 3, 4, 5 or 6 we reach first.
 * https://oeis.org/A174987
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = first of 3,4,5,6 reached by iterating k -> A167507(k)
 *            starting at k = n-1 (the OEIS terms correspond to starting
 *            values 0,1,2,...); computed by direct iteration
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static const int A167507_unit_len[20] = {
    4, 2, 4, 5, 6, 4, 3, 4, 4, 4, 3, 4, 5, 6, 8, 6, 5, 7, 7, 7
};

static const int A167507_tens_len[7] = {
    0, 0, 5, 6, 8, 9, 8
};

/* letters in French spelling of n, 0 < n < 100 */
static int A167507_below100(int n, bool terminal) {
    if (n < 20) return A167507_unit_len[n];
    int tens = n / 10, rem = n % 10;
    if (tens == 7) {                       /* soixante + 10..19 */
        int r = n - 60;
        if (r == 11) return 8 + 2 + A167507_unit_len[11];   /* soixante et onze */
        return 8 + A167507_unit_len[r];
    }
    if (tens == 8) {                       /* quatre-vingt(s) + 0..9 */
        if (rem == 0) return terminal ? 12 : 11;
        return 11 + A167507_unit_len[rem];
    }
    if (tens == 9) {                       /* quatre-vingt + 10..19 */
        return 11 + A167507_unit_len[10 + rem];
    }
    if (rem == 0) return A167507_tens_len[tens];
    if (rem == 1) return A167507_tens_len[tens] + 2 + A167507_unit_len[1]; /* et un */
    return A167507_tens_len[tens] + A167507_unit_len[rem];
}

/* letters in French spelling of n, 0 < n < 1000; terminal = word ends the number */
static int A167507_below1000(int n, bool terminal) {
    int hundreds = n / 100, rem = n % 100, len = 0;
    if (hundreds > 0) {
        if (hundreds > 1) len += A167507_unit_len[hundreds];
        len += 4;                                   /* cent */
        if (hundreds > 1 && rem == 0 && terminal) len += 1;  /* cents */
    }
    if (rem > 0) len += A167507_below100(rem, terminal);
    return len;
}

static long long A167507_french_len(idx_t n) {
    if (n == 0) return 4;                           /* zero */
    long long len = 0;
    idx_t billions = n / 1000000000ULL;
    idx_t millions = (n / 1000000ULL) % 1000ULL;
    idx_t thousands = (n / 1000ULL) % 1000ULL;
    idx_t rest = n % 1000ULL;
    if (billions > 0) {
        len += A167507_french_len(billions) + 8;   /* milliard */
        if (billions > 1) len += 1;
    }
    if (millions > 0) {
        len += A167507_below1000((int)millions, true) + 7;  /* million */
        if (millions > 1) len += 1;
    }
    if (thousands > 0) {
        if (thousands > 1) len += A167507_below1000((int)thousands, false);
        len += 5;                                   /* mille */
    }
    if (rest > 0) len += A167507_below1000((int)rest, true);
    return len;
}

seq_t a(idx_t n) {
    idx_t k = n - 1;
    while (!(k >= 3 && k <= 6)) {
        k = (idx_t)A167507_french_len(k);
    }
    return (seq_t)k;
}
