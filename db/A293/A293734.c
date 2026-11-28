/*
 * A293734  Number of multisets of nonempty words with a total of n letters
 *          over quaternary alphabet such that within each prefix of a word
 *          every letter of the alphabet is at least as frequent as the
 *          subsequent alphabet letter.
 * https://oeis.org/A293734
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: Product_{j>=1} 1/(1-x^j)^A005817(j); expanded factor by
 *            factor as 1/(1-x^j)^e = Sum_{k>=0} C(e+k-1,k) x^(j*k), e =
 *            A005817(j)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 20, u64 n <= 37, u128 n <= 71,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A005817_a(idx_t n) {
    idx_t i1 = (n + 1) / 2;
    idx_t i2 = n / 2 + 1;
    seq_t c = 1, c1 = 1;
    idx_t k;
    if (i1 == 0) c1 = c;
    for (k = 0; k < i2; k++) {
        uint64_t num = 4 * (uint64_t)k + 2;
        uint64_t den = (uint64_t)k + 2;
        uint64_t g = gcd_u64(num, den);
        c /= (seq_t)(den / g);
        c *= (seq_t)(num / g);
        if (k + 1 == i1) c1 = c;
    }
    return c1 * c;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    size_t j, k, m;
    seq_t *r = mem_new(seq_t, N + 1);
    seq_t *B = mem_new(seq_t, N + 1);
    seq_t res;
    r[0] = 1;
    for (j = 1; j <= N; j++) {
        seq_t e = A005817_a((idx_t)j);
        size_t K = N / j;
        B[0] = 1;
        for (k = 1; k <= K; k++) {
            /* B[k] = B[k-1] * (e+k-1) / k, exactly, without large intermediates */
            seq_t kk = (seq_t)k;
            seq_t g = gcd(B[k - 1], kk);
            seq_t q = kk / g;
            seq_t t = e + (seq_t)(k - 1);
            B[k] = (B[k - 1] / g) * (t / q);
        }
        for (m = N; m >= j; m--) {
            seq_t s = r[m];
            for (k = 1; k * j <= m; k++) s += B[k] * r[m - k * j];
            r[m] = s;
        }
    }
    res = r[N];
    mem_free(r);
    mem_free(B);
    return res;
}
