/*
 * A165598  Positions of zeros in A165597.
 * https://oeis.org/A165598
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index m >= 0 with A165597(m) = 0. A165597(m) =
 *            Sum_{k=1..m} (k|233)*(k|257) has period 59881 and zero sum per
 *            period, so zeros repeat: a(n) = floor(n/Z)*59881 + z(n mod Z),
 *            where z lists the zero positions in one period (found by a sieve
 *            of Legendre symbols)
 * Range:     u8 n <= 0, u16 n <= 167, u32 n <= 167, u64 n <= 167,
 *            u128 n <= 167, big any n
 * Validated: full, pass, 168 terms through n = 167 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A165598_P 59881U

static uint32_t A165598_zeros[A165598_P];
static uint32_t A165598_cnt = 0;

static int A165598_leg(uint32_t k, uint32_t p, const signed char *tab)
{
    (void)p;
    return tab[k];
}

static void A165598_init(void)
{
    if (A165598_cnt) return;
    signed char t233[233], t257[257];
    uint32_t i;
    for (i = 0; i < 233; i++) t233[i] = -1;
    for (i = 0; i < 257; i++) t257[i] = -1;
    t233[0] = 0; t257[0] = 0;
    for (i = 1; i < 233; i++) t233[(i * i) % 233] = 1;
    for (i = 1; i < 257; i++) t257[(i * i) % 257] = 1;

    int sum = 0;
    uint32_t c = 0;
    A165598_zeros[c++] = 0;
    for (i = 1; i < A165598_P; i++) {
        int s = A165598_leg(i % 233, 233, t233) * A165598_leg(i % 257, 257, t257);
        sum += s;
        if (sum == 0) A165598_zeros[c++] = i;
    }
    A165598_cnt = c;
}

seq_t a(idx_t n)
{
    A165598_init();
    idx_t q = n / A165598_cnt;
    idx_t r = n % A165598_cnt;
    return (seq_t)q * (seq_t)A165598_P + (seq_t)A165598_zeros[r];
}
