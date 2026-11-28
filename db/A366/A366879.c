/*
 * A366879  a(n) = A326938(A163511(n)), where A326938 is the Dirichlet inverse
 *          of the sum of divisors d of n such that n/d is odd.
 * https://oeis.org/A366879
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A326938(A163511(n)); A326938 is multiplicative with
 *            f(2)=-2, f(2^e)=0 for e>1, f(p)=-(p+1), f(p^2)=p, f(p^e)=0 for
 *            e>2 (p odd). A163511(n) is read as prime exponents (gap before
 *            the i-th set bit, plus 1 on the r-th prime) so the huge number
 *            is never formed
 * Range:     i8 n <= 52, i16 n <= 1705, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A366879_prime(int k) { /* k-th prime, k>=1 */
    uint64_t c = 1;
    int cnt = 0;
    while (cnt < k) {
        c++;
        int ok = 1;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = 0; break; }
        }
        if (ok) cnt++;
    }
    return c;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    int r = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    seq_t result = (seq_t)1;
    int total = 0;
    { idx_t t = n; while (t) { total += (int)(t & 1); t >>= 1; } }
    while (tmp) {
        if (tmp & 1) {
            r++;
            idx_t e = bitpos - prev - 1;
            if (r == total) e += 1;
            prev = bitpos;
            if (e > 0) {
                uint64_t p = A366879_prime(r);
                seq_t val;
                if (p == 2) {
                    val = (e == 1) ? (seq_t)-2 : (seq_t)0;
                } else if (e == 1) {
                    val = -(seq_t)(p + 1);
                } else if (e == 2) {
                    val = (seq_t)p;
                } else {
                    val = (seq_t)0;
                }
                if (val == 0) return (seq_t)0;
                result *= val;
            }
        }
        bitpos++;
        tmp >>= 1;
    }
    return result;
}
