/*
 * A344682  a(0) = 0, and for any n > 0, a(n) =
 *          A022290(A059893(A003754(n+1))).
 * https://oeis.org/A344682
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(0) = 0; a(n) = A022290(A059893(A003754(n+1))) for n > 0, with
 *            A003754 taken as 0, 1, 2, 3, 5, 6, 7, ... (0 is the first term).
 *            Computed by unranking the n-th number with no adjacent 0's in
 *            binary, reversing all bits but the leading one, then replacing
 *            2^k with Fibonacci(k+2)
 * Range:     u8 n <= 231, u16 n <= 10944, u32 n <= 10944, u64 n <= 10944,
 *            u128 n <= 10944, big any n
 * Validated: full, pass, 10945 terms through n = 10944 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    uint64_t u[100];
    seq_t f[100];
    int bits[100];
    int i;

    u[0] = 0;
    u[1] = 1;
    f[0] = (seq_t)0;
    f[1] = (seq_t)1;
    for (i = 2; i < 100; ++i) {
        u[i] = u[i - 1] + u[i - 2];
        f[i] = f[i - 1] + f[i - 2];
    }

    /* find bit length L of the n-th positive number with no adjacent 0's */
    uint64_t r = (uint64_t)n - 1;
    int L = 1;
    while (r >= u[L + 1]) {
        r -= u[L + 1];
        ++L;
    }

    /* unrank */
    bits[0] = 1;
    int prev = 1;
    for (i = 1; i < L; ++i) {
        int rem = L - 1 - i;
        if (prev == 1) {
            uint64_t cz = u[rem + 1];
            if (r < cz) {
                bits[i] = 0;
                prev = 0;
            } else {
                r -= cz;
                bits[i] = 1;
                prev = 1;
            }
        } else {
            bits[i] = 1;
            prev = 1;
        }
    }

    /* reverse all but the leading bit, then Fibonacci-weight */
    seq_t res = (seq_t)0;
    for (i = 0; i < L; ++i) {
        int b = (i == 0) ? bits[0] : bits[L - i];
        if (b) {
            int pos = L - 1 - i;
            res += f[pos + 2];
        }
    }
    return res;
}
