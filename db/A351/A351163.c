/*
 * A351163  Numbers k' / tau(k) such that tau(k) | k'.
 * https://oeis.org/A351163
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003415(k)/A000005(k) where k = A351048(n) is the n-th k
 *            with tau(k) | k'; found by search over k, with k' =
 *            k*Sum_{p^e||k} e/p
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A351163_CAP 8192

static uint64_t A351163_ks[A351163_CAP];
static uint64_t A351163_vals[A351163_CAP];
static idx_t A351163_cnt = 0;
static uint64_t A351163_next = 1;

/* returns 1 if tau(k) | k', setting *val = k'/tau(k) */
static int A351163_test(uint64_t k, uint64_t *val) {
    uint64_t m = k, d = 0, tau = 1, p;
    if (k == 1) {
        *val = 0;
        return 1;
    }
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            tau *= (e + 1);
            d += (k / p) * e;
        }
    }
    if (m > 1) {
        tau *= 2;
        d += k / m;
    }
    if (d % tau != 0)
        return 0;
    *val = d / tau;
    return 1;
}

seq_t a(idx_t n) {
    uint64_t v;
    if (n == 0)
        return (seq_t)0;
    if (n <= A351163_cnt)
        return (seq_t)A351163_vals[n - 1];
    while (A351163_cnt < (idx_t)A351163_CAP && A351163_cnt < n) {
        uint64_t k = A351163_next++;
        if (A351163_test(k, &v)) {
            A351163_ks[A351163_cnt] = k;
            A351163_vals[A351163_cnt] = v;
            A351163_cnt++;
        }
    }
    if (n <= A351163_cnt)
        return (seq_t)A351163_vals[n - 1];
    {
        idx_t c = A351163_cnt;
        uint64_t k = A351163_next;
        for (;; k++) {
            if (A351163_test(k, &v)) {
                c++;
                if (c == n)
                    return (seq_t)v;
            }
        }
    }
}
