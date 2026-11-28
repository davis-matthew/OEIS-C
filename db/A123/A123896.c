/*
 * A123896  a(n) = A123895(n^2).
 * https://oeis.org/A123896
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A123895(n^2); A123895 maps the decimal digits of m,
 *            prefixed with a 0, to a restricted growth string read in base 10
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n * (seq_t)n;
    int buf[256];
    int len = 0;
    while (x > 0 && len < 256) {
        buf[len++] = (int)(x % 10);
        x /= 10;
    }
    int digit_map[10];
    for (int i = 0; i < 10; ++i) digit_map[i] = -1;
    digit_map[0] = 0;          /* the prefixed leading zero */
    int next_code = 1;
    seq_t result = 0;
    for (int i = len - 1; i >= 0; --i) {
        int d = buf[i];
        if (digit_map[d] < 0) digit_map[d] = next_code++;
        result = result * 10 + (seq_t)digit_map[d];
    }
    return result;
}
