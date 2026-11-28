/*
 * A347963  Dirichlet convolution of A342001 with A003557.
 * https://oeis.org/A347963
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A003557(d) * A342001(n/d), where A003557(n) =
 *            n/rad(n), A342001(n) = rad(n)*Sum_{p^v||n} v/p, a(1)=0
 * Range:     u8 n <= 119, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static seq_t A003557_f(idx_t n)
{
    idx_t t = n;
    idx_t r = 1;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            idx_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            for (idx_t i = 1; i < e; ++i) r *= p;
        }
    }
    return (seq_t)r;
}

static seq_t A342001_f(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    idx_t t = n;
    seq_t rad = (seq_t)1;
    idx_t ps[64];
    idx_t es[64];
    size_t c = 0;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            idx_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            ps[c] = p; es[c] = e; ++c;
            rad *= (seq_t)p;
        }
    }
    if (t > 1) {
        ps[c] = t; es[c] = 1; ++c;
        rad *= (seq_t)t;
    }
    seq_t res = (seq_t)0;
    for (size_t i = 0; i < c; ++i)
        res += (seq_t)es[i] * (rad / (seq_t)ps[i]);
    return res;
}

seq_t a(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d <= n / d; ++d) {
        if (n % d == 0) {
            idx_t e = n / d;
            sum += A003557_f(d) * A342001_f(e);
            if (e != d)
                sum += A003557_f(e) * A342001_f(d);
        }
    }
    return sum;
}
