/*
 * A318442  a(n) = Sum_{d|n} [moebius(n/d) < 0]*A033879(d).
 * https://oeis.org/A318442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} [moebius(n/d) < 0]*(2*d - sigma(d))
 * Range:     i8 n <= 239, i16 n <= 18479, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A318442_mu(idx_t n)
{
    int cnt = 0;
    for (idx_t p = 2; p <= n / p; ++p) {
        if (n % p == 0) {
            n /= p;
            if (n % p == 0) return 0;
            ++cnt;
        }
    }
    if (n > 1) ++cnt;
    return (cnt & 1) ? -1 : 1;
}

static seq_t A318442_defic(idx_t n)
{
    seq_t sum = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            idx_t j = n / i;
            sum += (seq_t)i;
            if (i != j) sum += (seq_t)j;
        }
    }
    return (seq_t)2 * (seq_t)n - sum;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t total = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i != 0) continue;
        idx_t d1 = i, d2 = n / i;
        if (A318442_mu(n / d1) < 0) total += A318442_defic(d1);
        if (d1 != d2 && A318442_mu(n / d2) < 0) total += A318442_defic(d2);
    }
    return total;
}
