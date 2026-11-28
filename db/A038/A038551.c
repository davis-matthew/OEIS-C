/*
 * A038551  First differences of A003173.
 * https://oeis.org/A038551
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  fini, full, nonn
 * Formula:   a(n) = A003173(n+2) - A003173(n+1), where the Heegner numbers d
 *            are found by a search over squarefree d for which Q(sqrt(-d))
 *            has class number 1 (counting reduced primitive forms). The
 *            sequence is finite with 8 terms, and the function returns 0 past
 *            the end
 * Range:     u8 n <= 7, u16 n <= 7, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 7 (2026-11-21)
 * Helpers:   is_squarefree_i64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/is_squarefree_i64.h"

static long long A038551_gcd(long long x, long long y)
{
    if (x < 0) x = -x;
    if (y < 0) y = -y;
    while (y) { long long t = x % y; x = y; y = t; }
    return x;
}

/* number of reduced primitive forms (a,b,c), b^2 - 4ac = -N */
static long long A038551_classno(long long N)
{
    long long h = 0, a, b, c;
    for (a = 1; 3 * a * a <= N; a++) {
        for (b = -a + 1; b <= a; b++) {
            long long t = b * b + N;
            if (t % (4 * a) != 0) continue;
            c = t / (4 * a);
            if (c < a) continue;
            if (c == a && b < 0) continue;
            if (A038551_gcd(A038551_gcd(a, b), c) != 1) continue;
            h++;
        }
    }
    return h;
}

seq_t a(idx_t n)
{
    static long long terms[16];
    static int count = -1;
    if (count < 0) {
        long long d;
        int cnt = 0;
        for (d = 1; d <= 2000 && cnt < 16; d++) {
            long long N;
            if (!is_squarefree_i64(d)) continue;
            N = (d % 4 == 3) ? d : 4 * d;
            if (A038551_classno(N) == 1) terms[cnt++] = d;
        }
        count = cnt;
    }
    if (n + 1 >= (idx_t)count) return 0;
    return (seq_t)(terms[n + 1] - terms[n]);
}
