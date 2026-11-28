/*
 * A337303  Number of X-based filling of diagonals in a diagonal Latin square
 *          of order n.
 * https://oeis.org/A337303
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n! * A000316(floor(n/2)); A000316: (2*n-3)*a(n) =
 *            2*(n-1)*(2*n-1)^2*a(n-1) + 4*(n-1)*(2*n-3)*a(n-2) -
 *            16*(n-2)*(n-1)*(2*n-1)*a(n-3), a(0)=1, a(1)=0, a(2)=4
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 13, u128 n <= 21,
 *            big any n
 * Validated: full, pass, 101 terms through n = 100 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A000316_seq_is_big(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 130; i++) x = x * 2;
    return !(x == 0);
}

static seq_t A000316_a316_big(idx_t n)
{
    seq_t x0 = 1, x1 = 0, x2 = 4;
    idx_t k;
    if (n == 0) return x0;
    if (n == 1) return x1;
    if (n == 2) return x2;
    for (k = 3; k <= n; k++) {
        seq_t K = (seq_t)k;
        seq_t t = (seq_t)2 * (K - 1) * (2 * K - 1) * (2 * K - 1) * x2;
        t += (seq_t)4 * (K - 1) * (2 * K - 3) * x1;
        t -= (seq_t)16 * (K - 2) * (K - 1) * (2 * K - 1) * x0;
        t /= (2 * K - 3);
        x0 = x1;
        x1 = x2;
        x2 = t;
    }
    return x2;
}

static unsigned __int128 A000316_a316_inv(unsigned __int128 q)
{
    unsigned __int128 x = q;
    int i;
    for (i = 0; i < 7; i++)
        x *= (unsigned __int128)2 - q * x;
    return x;
}

static seq_t A000316_a316_fixed(idx_t n)
{
    unsigned __int128 x0 = 1, x1 = 0, x2 = 4;
    idx_t k;
    if (n == 0) return (seq_t)x0;
    if (n == 1) return (seq_t)x1;
    if (n == 2) return (seq_t)x2;
    for (k = 3; k <= n; k++) {
        unsigned __int128 K = (unsigned __int128)k;
        unsigned __int128 t = 2 * (K - 1) * (2 * K - 1) * (2 * K - 1) * x2;
        t += 4 * (K - 1) * (2 * K - 3) * x1;
        t -= 16 * (K - 2) * (K - 1) * (2 * K - 1) * x0;
        t *= A000316_a316_inv(2 * K - 3);
        x0 = x1;
        x1 = x2;
        x2 = t;
    }
    return (seq_t)x2;
}

static seq_t A000316_a(idx_t n)
{
    if (A000316_seq_is_big())
        return A000316_a316_big(n);
    return A000316_a316_fixed(n);
}

seq_t a(idx_t n)
{
    seq_t r = A000316_a(n / 2);
    idx_t i;
    for (i = 2; i <= n; i++)
        r = r * (seq_t)i;
    return r;
}
