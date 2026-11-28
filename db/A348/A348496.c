/*
 * A348496  a(n) = gcd(A018804(n), A347130(n)) / A003557(n).
 * https://oeis.org/A348496
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A018804(n), A347130(n)) / A003557(n), where A018804
 *            is Pillai's function (multiplicative, a(p^e) = p^(e-1)*((e+1)p -
 *            e)), A347130(n) = Sum_{d|n} d*(n/d)' and A003557(n) = n/rad(n)
 * Range:     u8 n <= 35, u16 n <= 1439, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/gcd.h"

static void A348496_rec(size_t idx, seq_t d, const seq_t n,
                        const uint64_t *pr, const int *ex, size_t cnt,
                        int *cur, seq_t *dir)
{
    if (idx == cnt) {
        seq_t m = n / d;
        seq_t der = 0;
        for (size_t i = 0; i < cnt; ++i) {
            int e = ex[i] - cur[i];
            if (e > 0) der += (seq_t)e * (m / (seq_t)pr[i]);
        }
        *dir += d * der;
        return;
    }
    seq_t d2 = d;
    for (int k = 0; k <= ex[idx]; ++k) {
        cur[idx] = k;
        A348496_rec(idx + 1, d2, n, pr, ex, cnt, cur, dir);
        d2 *= (seq_t)pr[idx];
    }
}

seq_t a(idx_t n)
{
    uint64_t pr[20];
    int ex[20];
    int cur[20];
    size_t cnt = 0;
    uint64_t t = (uint64_t)n;
    for (uint64_t p = 2; p * p <= t; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; ++e; }
            pr[cnt] = p; ex[cnt] = e; ++cnt;
        }
    }
    if (t > 1) { pr[cnt] = t; ex[cnt] = 1; ++cnt; }

    seq_t pill = 1;
    seq_t red = 1;   /* A003557 */
    for (size_t i = 0; i < cnt; ++i) {
        seq_t p = (seq_t)pr[i];
        seq_t pw = 1;
        for (int j = 1; j < ex[i]; ++j) pw *= p;
        red *= pw;
        pill *= pw * (((seq_t)ex[i] + 1) * p - (seq_t)ex[i]);
    }

    seq_t dir = 0;
    A348496_rec(0, 1, (seq_t)n, pr, ex, cnt, cur, &dir);

    return gcd(pill, dir) / red;
}
