/*
 * A354096  a(n) = A354092(sigma(A354091(n))).
 * https://oeis.org/A354096
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = A354092(sigma(A354091(n))); multiplicative, a(p^e) =
 *            A354092((q^(e+1)-1)/(q-1)), q = next prime == 2 (mod 3) after p
 *            if p == 2 (mod 3), else q = p
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a354096_isp(uint64_t x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    if (x % 3 == 0) return x == 3;
    for (uint64_t d = 5; d * d <= x; d += 6) {
        if (x % d == 0 || x % (d + 2) == 0) return false;
    }
    return true;
}

/* A354091 prime map */
static uint64_t a354096_next(uint64_t p) {
    if (p % 3 != 2) return p;
    uint64_t q = p + 3;
    while (!a354096_isp(q)) q += 3;
    return q;
}

/* A354092 prime map */
static uint64_t a354096_prev(uint64_t r) {
    if (r == 2) return 1;
    if (r % 3 != 2) return r;
    uint64_t q = r - 3;
    while (q > 2 && !a354096_isp(q)) q -= 3;
    return q;
}

/* A354092 applied to a native value */
static seq_t a354096_f(uint64_t m) {
    seq_t res = (seq_t)1;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            uint64_t b = a354096_prev(p);
            for (uint64_t i = 0; i < e; ++i) res *= (seq_t)b;
        }
    }
    if (m > 1) res *= (seq_t)a354096_prev(m);
    return res;
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    seq_t res = (seq_t)1;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            uint64_t q = a354096_next(p);
            uint64_t s = 1, t = 1;
            for (uint64_t i = 0; i < e; ++i) { t *= q; s += t; }
            res *= a354096_f(s);
        }
    }
    if (m > 1) {
        uint64_t q = a354096_next(m);
        res *= a354096_f(q + 1);
    }
    return res;
}
