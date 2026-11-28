/*
 * A234300  Number of unit squares, aligned with a Cartesian grid, partially
 *          encircled along the edge of the first quadrant of a circle
 *          centered at the origin ordered by increasing radius.
 * https://oeis.org/A234300
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(2k+1) = a(2k) + 2*A000161(s) - A010052(s/2) with s =
 *            A001481(k+1); a(2k) = a(2k-1) - 2*(A000161(s) - A010052(s)) +
 *            A010052(s/2) with s = A001481(k+1); a(0) = 0. Computed
 *            iteratively, walking through the sums of two squares.
 *            (A010052(s/2) is 0 when s is odd.)
 * Range:     u8 n <= 4999, u16 n <= 4999, u32 n <= 4999, u64 n <= 4999,
 *            u128 n <= 4999, big any n
 * Validated: full, pass, 5000 terms through n = 4999 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t a234300_isq(uint64_t x) {
    uint64_t r = 0;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static int a234300_is_sq(uint64_t x) {
    uint64_t r = a234300_isq(x);
    return r * r == x;
}

/* number of partitions of m into 2 squares (A000161) */
static uint64_t a234300_two_sq(uint64_t m) {
    uint64_t c = 0;
    for (uint64_t i = 0; 2 * i * i <= m; i++) {
        if (a234300_is_sq(m - i * i)) c++;
    }
    return c;
}

/* next number > s that is a sum of two squares */
static uint64_t a234300_next(uint64_t s) {
    for (;;) {
        s++;
        if (a234300_two_sq(s) > 0) return s;
    }
}

static int a234300_half_sq(uint64_t s) {
    if (s & 1) return 0;
    return a234300_is_sq(s / 2);
}

seq_t a(idx_t n) {
    seq_t v = 0;
    uint64_t s = 0; /* A001481(1) = 0 */
    idx_t j = 0;
    while (j < n) {
        /* step to odd index j+1 using s = A001481(k+1) */
        uint64_t c = a234300_two_sq(s);
        v = v + (seq_t)(2 * c);
        if (a234300_half_sq(s)) v = v - 1;
        j++;
        if (j == n) break;
        /* step to even index j+1 using next s */
        s = a234300_next(s);
        uint64_t c2 = a234300_two_sq(s);
        uint64_t q = a234300_is_sq(s) ? 1 : 0;
        if (a234300_half_sq(s)) v = v + 1;
        v = v - (seq_t)(2 * (c2 - q));
        j++;
    }
    return v;
}
