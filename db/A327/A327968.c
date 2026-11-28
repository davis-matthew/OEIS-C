/*
 * A327968  a(0) = a(1) = 0, a(prime) = 1, and for all other numbers, a(n) =
 *          the first noncomposite reached when iterating A327965, or -1 if no
 *          noncomposite is ever reached.
 * https://oeis.org/A327968
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = a(1) = 0; a(p) = 1 for prime p; otherwise iterate x ->
 *            A327965(x) starting from n until a noncomposite (0, 1 or a
 *            prime) is reached and return it, or -1 if none is ever reached
 *            (search by iteration)
 * Range:     u8 n <= 95, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A327968_isprime(seq_t m)
{
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0 || m % 3 == 0) return false;
    for (seq_t d = 5; d <= m / d; d += 6) {
        if (m % d == 0 || m % (d + 2) == 0) return false;
    }
    return true;
}

static seq_t A327968_deriv(seq_t n)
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

static seq_t A327968_tame(seq_t m)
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

static seq_t A327968_step(seq_t n)
{
    if (n < 2) return 0;
    return A327968_tame(A327968_deriv(n));
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    seq_t m = (seq_t)n;
    if (A327968_isprime(m)) return 1;
    for (int it = 0; it < 2000; it++) {
        m = A327968_step(m);
        if (m < 2 || A327968_isprime(m)) return m;
    }
    return (seq_t)0 - 1;
}
