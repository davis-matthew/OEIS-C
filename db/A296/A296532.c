/*
 * A296532  Number of nonequivalent noncrossing trees with n edges up to
 *          rotation.
 * https://oeis.org/A296532
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A000139(n) + [n odd]*A006013((n-1)/2)) / 2, i.e. a(2n) =
 *            A001764(2n)/(2n+1) = A000139(2n)/2, a(2n-1) = (A001764(2n-1) +
 *            n*A006013(n-1))/(2n), with A000139(n) =
 *            A000139(n-1)*3(3n-1)(3n-2)/(2(2n+1)(n+1)), A000139(0)=2. The
 *            last step is folded into the halving, so A000139(n) itself is
 *            never...
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 16, u64 n <= 28, u128 n <= 52,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"

static seq_t A000139_a(idx_t n)
{
    seq_t v = 2;
    idx_t k;
    for (k = 1; k <= n; k++) {
        unsigned long long num = 3ULL * (3ULL * k - 1) * (3ULL * k - 2);
        unsigned long long den = 2ULL * (2ULL * k + 1) * (k + 1);
        unsigned long long r = (unsigned long long)(v % (seq_t)den);
        unsigned long long g = gcd_u64(r, den);
        unsigned long long d2;
        v /= (seq_t)g;
        d2 = den / g;
        v *= (seq_t)(num / d2);
    }
    return v;
}

static seq_t A006013_a(idx_t n) {
    seq_t r = 1;
    idx_t k;
    for (k = 1; k <= n; k++) {
        uint64_t num[3], den[3];
        int i, j;
        num[0] = 3; num[1] = 3 * (uint64_t)k + 1; num[2] = 3 * (uint64_t)k - 1;
        den[0] = 2; den[1] = (uint64_t)k + 1; den[2] = 2 * (uint64_t)k + 1;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3 && den[i] > 1; j++) {
                uint64_t g = gcd_u64(num[j], den[i]);
                num[j] /= g;
                den[i] /= g;
            }
            if (den[i] > 1) {
                uint64_t rem = (uint64_t)(r % (seq_t)den[i]);
                uint64_t g = gcd_u64(rem, den[i]);
                r /= (seq_t)g;
                den[i] /= g;
            }
        }
        for (j = 0; j < 3; j++) r *= (seq_t)num[j];
        for (i = 0; i < 3; i++) if (den[i] > 1) r /= (seq_t)den[i];
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t v, q, c, res;
    unsigned long long num, den, r, g, d2, m;
    int par;

    if (n == 0) return 1;

    /* A000139(n) = v * m, computed without forming the product */
    v = A000139_a(n - 1);
    num = 3ULL * (3ULL * n - 1) * (3ULL * n - 2);
    den = 2ULL * (2ULL * n + 1) * (n + 1);
    r = (unsigned long long)(v % (seq_t)den);
    g = gcd_u64(r, den);
    v /= (seq_t)g;
    d2 = den / g;
    m = num / d2;

    /* q = floor(v*m/2), par = (v*m) mod 2 */
    if ((m & 1ULL) == 0) {
        q = v * (seq_t)(m / 2);
        par = 0;
    } else if ((v & 1) == 0) {
        q = (v / 2) * (seq_t)m;
        par = 0;
    } else {
        q = v * (seq_t)((m - 1) / 2) + (v - 1) / 2;
        par = 1;
    }

    if ((n & 1) == 0) return q;

    c = A006013_a((n - 1) / 2);
    res = q + c / 2;
    if (par + (int)(c & 1) == 2) res += 1;
    return res;
}
