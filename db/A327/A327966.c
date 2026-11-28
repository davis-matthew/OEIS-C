/*
 * A327966  Number of iterations of "tamed variant of arithmetic derivative",
 *          A327965 needed to reach 0 from n, or -1 if zero is never reached.
 * https://oeis.org/A327966
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; for n > 0, a(n) = 1 + a(A327965(n)); A327965(n) =
 *            A327938(A003415(n)) for n > 1, A327965(0) = A327965(1) = 0
 *            (computed by iteration)
 * Range:     u8 n <= 95, u16 n <= 13311, u32 n <= 90609, u64 n <= 90609,
 *            u128 n <= 90609, big any n
 * Validated: full, pass, 90610 terms through n = 90609 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A327966_deriv(seq_t n)
{
    if (n < 2) return 0;
    seq_t result = 0;
    seq_t rem = n;
    for (seq_t p = 2; p <= rem / p; p++) {
        int e = 0;
        while (rem % p == 0) {
            e++;
            rem /= p;
        }
        if (e > 0) result += (n / p) * (seq_t)e;
    }
    if (rem > 1) result += n / rem;
    return result;
}

static seq_t A327966_tame(seq_t m)
{
    if (m < 1) return 0;
    seq_t result = 1;
    seq_t rem = m;
    for (seq_t p = 2; p <= rem / p; p++) {
        if (rem % p == 0) {
            seq_t e = 0;
            while (rem % p == 0) {
                rem /= p;
                e++;
            }
            seq_t r = e % p;
            for (seq_t i = 0; i < r; i++) result *= p;
        }
    }
    if (rem > 1) result *= rem;
    return result;
}

static seq_t A327966_step(seq_t n)
{
    if (n < 2) return 0;
    return A327966_tame(A327966_deriv(n));
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t count = 0;
    long long guard = 0;
    while (x != 0) {
        x = A327966_step(x);
        count++;
        if (++guard > 100000) return (seq_t)0 - (seq_t)1;
    }
    return count;
}
