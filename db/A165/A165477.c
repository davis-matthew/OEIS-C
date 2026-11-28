/*
 * A165477  Partial sums of A165476.
 * https://oeis.org/A165477
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = Sum_{k=0..n} Legendre(k,131071); periodic with period
 *            131071, so a(n) = a(n mod 131071). Computed with a table of
 *            quadratic residues and prefix sums
 * Range:     u8 n <= 19027, u16 n <= 131071, u32 n <= 131071, u64 n <= 131071,
 *            u128 n <= 131071, big any n
 * Validated: full, pass, 131072 terms through n = 131071 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A165477_P 131071u

static int A165477_tab[A165477_P];
static bool A165477_ready = false;

static void A165477_init(void) {
    static signed char leg[A165477_P];
    uint64_t x;
    uint32_t i;
    int s = 0;
    for (i = 0; i < A165477_P; i++) leg[i] = -1;
    leg[0] = 0;
    for (x = 1; x < A165477_P; x++) leg[(x * x) % A165477_P] = 1;
    for (i = 0; i < A165477_P; i++) {
        s += leg[i];
        A165477_tab[i] = s;
    }
    A165477_ready = true;
}

seq_t a(idx_t n) {
    if (!A165477_ready) A165477_init();
    return (seq_t)A165477_tab[n % A165477_P];
}
