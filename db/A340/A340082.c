/*
 * A340082  a(n) = A003958(n) / gcd(n-1, A003958(n)).
 * https://oeis.org/A340082
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003958(n) / gcd(n-1, A003958(n)), A003958 multiplicative
 *            with A003958(p^e) = (p-1)^e
 * Range:     u8 n <= 513, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8191 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A340082_gcd(idx_t x, idx_t y) {
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static idx_t A340082_mulmod(idx_t a, idx_t b, idx_t m) {
    return (idx_t)(((unsigned __int128)a * b) % m);
}

seq_t a(idx_t n) {
    if (n <= 2) return (seq_t)1;
    idx_t m = n - 1;
    idx_t fs[24];
    idx_t es[24];
    int cnt = 0;
    idx_t r = 1 % m;
    idx_t temp = n;
    for (idx_t p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            idx_t e = 0;
            while (temp % p == 0) {
                temp /= p;
                e++;
                r = A340082_mulmod(r, (p - 1) % m, m);
            }
            fs[cnt] = p - 1;
            es[cnt] = e;
            cnt++;
        }
    }
    if (temp > 1) {
        r = A340082_mulmod(r, (temp - 1) % m, m);
        fs[cnt] = temp - 1;
        es[cnt] = 1;
        cnt++;
    }
    idx_t rem = A340082_gcd(m, r); /* gcd(n-1, A003958(n)) */
    seq_t result = 1;
    for (int i = 0; i < cnt; i++) {
        idx_t f = fs[i];
        for (idx_t k = 0; k < es[i]; k++) {
            idx_t d = A340082_gcd(f, rem);
            rem /= d;
            result *= (seq_t)(f / d);
        }
    }
    return result;
}
