/*
 * A285111  Permutation of nonnegative integers: a(1) = 0, a(2) = 1,
 *          a(A005117(1+n)) = 2*a(n), a(A065642(n)) = 1 + 2*a(n).
 * https://oeis.org/A285111
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=0, a(2)=1; for n>2: if n squarefree, a(n)=2*a(A013928(n))
 *            with A013928(n)=#squarefree numbers < n; else
 *            a(n)=1+2*a(A285328(n)) with A285328(n)=max{m<n : rad(m)=rad(n)}
 * Range:     u8 n <= 53, u16 n <= 287, u32 n <= 2159, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A285111_rad(uint64_t n) {
    uint64_t r = 1;
    for (uint64_t p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            r *= p;
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) r *= n;
    return r;
}

static int A285111_mu_small(uint64_t d) {
    int c = 0;
    for (uint64_t p = 2; p * p <= d; p++) {
        if (d % p == 0) {
            d /= p;
            if (d % p == 0) return 0;
            c++;
        }
    }
    if (d > 1) c++;
    return (c & 1) ? -1 : 1;
}

/* number of squarefree k with 1 <= k <= m */
static uint64_t A285111_sqfree_count(uint64_t m) {
    long long s = 0;
    for (uint64_t d = 1; d * d <= m; d++) {
        int mu = A285111_mu_small(d);
        if (mu) s += (long long)mu * (long long)(m / (d * d));
    }
    return (uint64_t)s;
}

seq_t a(idx_t n) {
    unsigned char bits[128];
    int nb = 0;
    uint64_t m = (uint64_t)n;
    while (m > 2) {
        uint64_t r = A285111_rad(m);
        if (r == m) {
            bits[nb++] = 0;
            m = A285111_sqfree_count(m - 1);
        } else {
            bits[nb++] = 1;
            uint64_t c = m - r;
            while (A285111_rad(c) != r) c -= r;
            m = c;
        }
    }
    seq_t v = (m == 2) ? 1 : 0;
    for (int i = nb - 1; i >= 0; i--) {
        v = v * 2 + bits[i];
    }
    return v;
}
