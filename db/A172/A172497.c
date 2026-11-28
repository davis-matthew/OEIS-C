/*
 * A172497  Triangle T(n, k) = round( c(n)/(c(k)*c(n-k)) ) where c(n) =
 *          Product_{j=1..n} A029826(j+10), read by rows.
 * https://oeis.org/A172497
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy, less
 * Formula:   T(n, k) = round( c(n)/(c(k)*c(n-k)) ), c(n) = Product_{j=1..n}
 *            A029826(j+10), * where A029826 is taken with Mathematica's
 *            1-based list indexing, i.e. * A029826(j+10) = [x^(j+9)]
 *            1/(x^10+x^9-x^7-x^6-x^5-x^4-x^3+x+1). * The series obeys s(m) =
 *            -s(m-1) + s(m-3)+s(m-4)+s(m-5)+s(m-6)+s(m-7) - s(m-9) -...
 * Range:     u8 n <= 82, u16 n <= 159, u32 n <= 309, u64 n <= 576,
 *            u128 n <= 1148, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    /* locate row r and column k */
    idx_t r = 0, rem = n;
    while (rem > r) { rem -= r + 1; r++; }
    idx_t k = rem;
    if (k > r - k) k = r - k;
    if (k == 0) return (seq_t)1;

    size_t m = (size_t)r + 12;
    if (m < 12) m = 12;
    seq_t *mag = mem_new(seq_t, m);
    bool *neg = (bool *)malloc(m * sizeof(bool));
    {
        static const int init[10] = {1, -1, 1, 0, 0, 1, 0, 1, 0, 1};
        for (size_t i = 0; i < 10; ++i) {
            mag[i] = (seq_t)(init[i] < 0 ? -init[i] : init[i]);
            neg[i] = init[i] < 0;
        }
    }
    {
        static const int offs[8] = {1, 3, 4, 5, 6, 7, 9, 10};
        static const int coef[8] = {-1, 1, 1, 1, 1, 1, -1, -1};
        for (size_t i = 10; i < m; ++i) {
            seq_t P = (seq_t)0, N = (seq_t)0;
            for (int t = 0; t < 8; ++t) {
                size_t j = i - (size_t)offs[t];
                bool positive = (coef[t] > 0) != neg[j];
                if (positive) P += mag[j]; else N += mag[j];
            }
            if (P >= N) { mag[i] = P - N; neg[i] = false; }
            else        { mag[i] = N - P; neg[i] = true; }
        }
    }

    size_t kk = (size_t)k;
    seq_t *num = mem_new(seq_t, kk);
    seq_t *den = mem_new(seq_t, kk);
    for (size_t i = 0; i < kk; ++i) {
        num[i] = mag[(size_t)(r - k) + 1 + i + 9];
        den[i] = mag[i + 1 + 9];
    }

    seq_t result = (seq_t)0;
    bool zero_den = false, zero_num = false;
    for (size_t i = 0; i < kk; ++i) {
        if (den[i] == 0) zero_den = true;
        if (num[i] == 0) zero_num = true;
    }
    if (!zero_den && !zero_num) {
        /* cancel common factors */
        for (size_t i = 0; i < kk; ++i) {
            for (size_t j = 0; j < kk && den[i] != 1; ++j) {
                seq_t g = gcd(den[i], num[j]);
                if (g > 1) { den[i] /= g; num[j] /= g; }
            }
        }
        seq_t D = (seq_t)1;
        for (size_t i = 0; i < kk; ++i) D *= den[i];
        /* N = q*D + rr, built incrementally */
        seq_t q = (seq_t)1 / D, rr = (seq_t)1 % D;
        for (size_t j = 0; j < kk; ++j) {
            seq_t f = num[j];
            seq_t t = rr * f;
            q = q * f + t / D;
            rr = t % D;
        }
        /* round half to even (as Mathematica's Round and the b-file) */
        if (rr != 0 && (rr > D - rr || (rr == D - rr && (q & 1) != 0))) q += 1;
        result = q;
    }

    mem_free(num);
    mem_free(den);
    mem_free(mag);
    free(neg);
    return result;
}
