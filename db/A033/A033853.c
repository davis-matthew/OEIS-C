/*
 * A033853  Integers k such that j(k)*d(k)=phi(k), where j = A033831.
 * https://oeis.org/A033853
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th integer k with A033831(k)*tau(k) = phi(k); found by
 *            a search over k, cached in static state
 * Range:     u8 n <= 6, u16 n <= 19, u32 n <= 19, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A033853_j(idx_t n)
{
    idx_t count = 0, i;
    for (i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            idx_t d1 = i, d2 = n / i;
            if (d1 >= 3 && d2 <= d1 - 2) ++count;
            if (d2 != d1 && d2 >= 3 && d1 <= d2 - 2) ++count;
        }
    }
    return count;
}

static void A033853_dphi(idx_t n, idx_t *dd, idx_t *ph)
{
    idx_t d = 1, phi = n, p;
    for (p = 2; p <= n / p; ++p) {
        if (n % p == 0) {
            idx_t e = 0;
            while (n % p == 0) { n /= p; ++e; }
            d *= (e + 1);
            phi = phi / p * (p - 1);
        }
    }
    if (n > 1) {
        d *= 2;
        phi = phi / n * (n - 1);
    }
    *dd = d;
    *ph = phi;
}

#define A033853_CAP 256

seq_t a(idx_t n)
{
    static idx_t found[A033853_CAP];
    static idx_t cnt = 0;
    static idx_t next_k = 1;
    static idx_t last_k = 0;   /* last term found (for counts beyond cache) */
    static idx_t total = 0;    /* total terms found */

    if (n >= 1 && n <= cnt) return (seq_t)found[n - 1];

    while (total < n) {
        idx_t k = next_k++;
        idx_t d, phi;
        idx_t j = A033853_j(k);
        if (j == 0) continue;
        A033853_dphi(k, &d, &phi);
        if (j * d == phi) {
            ++total;
            last_k = k;
            if (cnt < A033853_CAP) found[cnt++] = k;
        }
    }
    return (seq_t)last_k;
}
