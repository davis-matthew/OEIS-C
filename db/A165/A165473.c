/*
 * A165473  Positions of zeros in A165472.
 * https://oeis.org/A165473
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th (0-based) index m >= 0 with A165472(m) = 0, where
 *            A165472(m) = sum_{i=1}^{m mod 65537} Legendre(i/65537), taken
 *            periodic in m with period 65537 as in the validated code; found
 *            by sieving one period and listing its zeros
 * Range:     u8 n <= 20, u16 n <= 609, u32 n <= 612, u64 n <= 612,
 *            u128 n <= 612, big any n
 * Validated: full, pass, 613 terms through n = 612 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A165473_P 65537u

static bool A165473_init = false;
static unsigned char A165473_res[A165473_P];
static uint32_t A165473_pos[A165473_P + 1];
static uint64_t A165473_cnt = 0;

static void A165473_setup(void)
{
    uint64_t i;
    int cum = 0;
    for (i = 1; i < A165473_P; ++i)
        A165473_res[(i * i) % A165473_P] = 1;
    A165473_cnt = 0;
    /* r = 0 : empty sum */
    A165473_pos[A165473_cnt++] = 0;
    for (i = 1; i < A165473_P; ++i) {
        cum += A165473_res[i] ? 1 : -1;
        if (cum == 0)
            A165473_pos[A165473_cnt++] = (uint32_t)i;
    }
    A165473_init = true;
}

seq_t a(idx_t n)
{
    if (!A165473_init)
        A165473_setup();
    idx_t q = n / A165473_cnt;
    idx_t r = n % A165473_cnt;
    return (seq_t)q * (seq_t)A165473_P + (seq_t)A165473_pos[r];
}
