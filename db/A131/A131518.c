/*
 * A131518  Number of partitions of the graph G_n (defined below) into
 *          "strokes".
 * https://oeis.org/A131518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A088009(n) + (n even ? n!*(n/2+1) : 0);
 *            A088009(0)=A088009(1)=A088009(2)=1, A088009(3)=7,
 *            A088009(n)=A088009(n-1)+2*(n-2)*(n-1)*A088009(n-2)+(n-2)*(n-1)*A088009(n-3)-(n-4)*(n-3)*(n-2)*(n-1)*A088009(n-4)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 19, u128 n <= 32,
 *            big any n
 * Validated: full, pass, 440 terms through n = 440 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>

static seq_t A131518_b(idx_t n)
{
    if (n <= 2) return (seq_t)1;
    if (n == 3) return (seq_t)7;
    seq_t p4 = 1, p3 = 1, p2 = 1, p1 = 7; /* a(i-4..i-1) at i=4 */
    seq_t cur = 0;
    for (idx_t i = 4; i <= n; ++i) {
        seq_t m1 = (seq_t)(i - 2);
        seq_t m2 = (seq_t)(i - 1);
        seq_t m3 = (seq_t)(i - 3);
        seq_t m4 = (seq_t)(i - 4);
        seq_t t = p1;
        seq_t x = p2 * m1 * m2 * 2;
        t += x;
        x = p3 * m1 * m2;
        t += x;
        x = p4 * m1 * m2 * m3 * m4;
        t -= x;
        cur = t;
        p4 = p3; p3 = p2; p2 = p1; p1 = cur;
    }
    return cur;
}

seq_t a(idx_t n)
{
    seq_t r = A131518_b(n);
    r *= 2;
    if ((n & 1) == 0) {
        seq_t f = 1;
        for (idx_t i = 2; i <= n; ++i) f *= (seq_t)i;
        seq_t k = (seq_t)(n / 2) + 1;
        f *= k;
        r += f;
    }
    return r;
}
