/*
 * A024371  Sum_{ k=1 ... floor(n/2) } A023532(k)*Fib(n-k).
 * https://oeis.org/A024371
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor(n/2)} A023532(k)*Fib(n-k+1), with
 *            Fib(1)=Fib(2)=1; A023532(k)=0 iff k=m*(m+3)/2 for some m>=0,
 *            else 1
 * Range:     u8 n <= 12, u16 n <= 23, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t half = n / 2;
    /* F[i] = Fib(i), i = 0..n */
    seq_t *F = mem_new(seq_t, (size_t)n + 2);
    F[0] = 0;
    F[1] = 1;
    for (idx_t i = 2; i <= n; i++) F[i] = F[i - 1] + F[i - 2];

    seq_t sum = 0;
    idx_t m = 1;
    idx_t zero = 2; /* next k where A023532(k)=0: m*(m+3)/2 */
    for (idx_t k = 1; k <= half; k++) {
        if (k == zero) {
            m++;
            zero = m * (m + 3) / 2;
            continue;
        }
        sum += F[n - k + 1];
    }
    mem_free(F);
    return sum;
}
