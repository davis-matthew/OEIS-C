/*
 * A246209  Permutation of nonnegative integers: a(0) = 0, a(1) = 1, a(2n) =
 *          A117967(1+a(n)), a(2n+1) = A117968(a(n)).
 * https://oeis.org/A246209
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, a(1) = 1, a(2n) = A117967(1+a(n)), a(2n+1) =
 *            A117968(a(n)); computed as a(n) = A246207(A054429(n))
 * Range:     u8 n <= 31, u16 n <= 1023, u32 n <= 2047, u64 n <= 2047,
 *            u128 n <= 2047, big any n
 * Validated: full, pass, 2048 terms through n = 2047 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

/* Apply A117968 (useNeg = true) or A117967 (useNeg = false) to x. */
static seq_t A246209_perm(seq_t x, bool useNeg)
{
    if (x == (seq_t)0)
        return (seq_t)0;
    seq_t res = (seq_t)0;
    seq_t p3 = (seq_t)1;
    while (x > (seq_t)0) {
        seq_t r = x % (seq_t)3;
        x /= (seq_t)3;
        seq_t m;
        if (r == (seq_t)2) {
            x += (seq_t)1;
            m = useNeg ? (seq_t)1 : (seq_t)2;
        } else if (r == (seq_t)1) {
            m = useNeg ? (seq_t)2 : (seq_t)1;
        } else {
            m = (seq_t)0;
        }
        res += m * p3;
        p3 *= (seq_t)3;
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    /* A054429: reverse within block of 2^k */
    int k = 0;
    while (k < 63 && (n >> (k + 1)) != 0)
        k++;
    idx_t start = ((idx_t)1) << k;
    idx_t last = start + (start - 1);
    idx_t m = last - (n - start);

    /* A246207(m): process bits after leading one, high to low */
    seq_t v = (seq_t)1;
    for (int i = k - 1; i >= 0; i--) {
        if (((m >> i) & 1) == 0)
            v = A246209_perm(v, true);
        else
            v = A246209_perm(v + (seq_t)1, false);
    }
    return v;
}
