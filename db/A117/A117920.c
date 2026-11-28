/*
 * A117920  Number of digits in the decimal expansion of the regular unit
 *          fractions 1/A003592.
 * https://oeis.org/A117920
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = max(i,j) where A003592(n) = 2^i*5^j (1/(2^i*5^j)
 *            terminates after max(i,j) digits)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned short *A117920_e2 = NULL;
static unsigned short *A117920_e5 = NULL;
static idx_t A117920_len = 0, A117920_cap = 0;
static idx_t A117920_i2 = 0, A117920_i5 = 0;

static const double A117920_L5 = 2.32192809488736234787;

static double A117920_key(unsigned x, unsigned y) {
    return (double)x + (double)y * A117920_L5;
}

static void A117920_extend(idx_t n) {
    if (n <= A117920_len) return;
    if (n > A117920_cap) {
        idx_t nc = A117920_cap ? A117920_cap : 64;
        while (nc < n) nc *= 2;
        A117920_e2 = (unsigned short *)realloc(A117920_e2, nc * sizeof(unsigned short));
        A117920_e5 = (unsigned short *)realloc(A117920_e5, nc * sizeof(unsigned short));
        A117920_cap = nc;
    }
    if (A117920_len == 0) {
        A117920_e2[0] = 0;
        A117920_e5[0] = 0;
        A117920_len = 1;
    }
    while (A117920_len < n) {
        unsigned x2 = (unsigned)A117920_e2[A117920_i2] + 1, y2 = A117920_e5[A117920_i2];
        unsigned x5 = A117920_e2[A117920_i5], y5 = (unsigned)A117920_e5[A117920_i5] + 1;
        unsigned x, y;
        if (x2 == x5 && y2 == y5) {
            x = x2; y = y2;
            A117920_i2++; A117920_i5++;
        } else if (A117920_key(x2, y2) < A117920_key(x5, y5)) {
            x = x2; y = y2;
            A117920_i2++;
        } else {
            x = x5; y = y5;
            A117920_i5++;
        }
        A117920_e2[A117920_len] = (unsigned short)x;
        A117920_e5[A117920_len] = (unsigned short)y;
        A117920_len++;
    }
}

seq_t a(idx_t n) {
    if (n < 1) n = 1;
    A117920_extend(n);
    unsigned x = A117920_e2[n - 1], y = A117920_e5[n - 1];
    return (seq_t)(x > y ? x : y);
}
