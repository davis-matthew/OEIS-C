/*
 * A324335  a(n) = A323363(A005940(1+n)), where A005940 is the Doudna sequence
 *          and A323363 is the Dirichlet inverse of Dedekind's psi.
 * https://oeis.org/A324335
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A323363(A005940(1+n)); A005940(1+n) = Product
 *            prime(k)^e_k from the binary digits of n, and A323363(p^e) =
 *            (-1)^e * (p+1), multiplicative
 * Range:     i8 n <= 40, i16 n <= 1193, i32 n <= 16383, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A324335_small_prime(int k)
{
    /* k-th prime (k >= 1) by trial division; k is at most about 65 here */
    uint64_t c = 1;
    int cnt = 0;
    while (cnt < k) {
        ++c;
        bool pr = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { pr = false; break; }
        }
        if (pr) ++cnt;
    }
    return c;
}

seq_t a(idx_t n)
{
    unsigned cnt[80];
    for (int j = 0; j < 80; ++j) cnt[j] = 0;

    idx_t m = n;
    int i = 1;
    while (m > 0) {
        if (m & 1) {
            cnt[i]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }

    seq_t result = 1;
    for (int j = 1; j < 80; ++j) {
        if (cnt[j] > 0) {
            seq_t f = (seq_t)(A324335_small_prime(j) + 1);
            if (cnt[j] & 1U) f = -f;
            result = result * f;
        }
    }
    return result;
}
