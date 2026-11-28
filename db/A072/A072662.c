/*
 * A072662  Composition of the A059906 and A048679, i.e., a(n) =
 *          A059906(A048679(n)).
 * https://oeis.org/A072662
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A059906(A048679(n)); A048679(n) = Zeckendorf (fibbinary)
 *            expansion of n with 01->1 applied to its bits, A059906(m) =
 *            odd-indexed bits of m compressed
 * Range:     u8 n <= 101, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 102 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t F[100];
    int cnt = 0;
    F[0] = 1; F[1] = 2; cnt = 2;
    while (cnt < 100) {
        uint64_t nx = F[cnt - 1] + F[cnt - 2];
        if (nx < F[cnt - 1]) break;
        F[cnt++] = nx;
    }

    if (n == 0) return (seq_t)0;

    unsigned char z[100];
    uint64_t r = (uint64_t)n;
    int top = -1;
    for (int i = cnt - 1; i >= 0; --i) {
        if (r >= F[i]) {
            z[i] = 1;
            r -= F[i];
            if (top < 0) top = i;
        } else {
            z[i] = 0;
        }
    }

    /* compressed string, MSB first */
    unsigned char s[100];
    int L = 0;
    s[L++] = 1;
    int i = top - 1;
    while (i >= 0) {
        if (z[i] == 0 && i > 0 && z[i - 1] == 1) {
            s[L++] = 1;
            i -= 2;
        } else {
            s[L++] = z[i];
            i--;
        }
    }

    /* A059906: odd-indexed bits (LSB index k) compressed */
    int msb = L - 1;
    int maxpos = (msb & 1) ? msb : msb - 1;
    seq_t result = 0;
    for (int k = maxpos; k >= 1; k -= 2) {
        result = (result << 1) | (seq_t)s[L - 1 - k];
    }
    return result;
}
