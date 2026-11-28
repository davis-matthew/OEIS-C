/*
 * A138296  Table T(k,n) read along antidiagonals: sum of the k-th powers of
 *          the distinct prime factors of A024619(n).
 * https://oeis.org/A138296
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(k,n) = sum_{p prime, p | A024619(n)} p^k, read by
 *            antidiagonals (k from d down to 1, n from 1 up to d); A024619(n)
 *            is found by direct search
 * Range:     u8 n <= 10, u16 n <= 29, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t T_pw(uint64_t p, uint64_t k)
{
    seq_t r = 1;
    for (uint64_t i = 0; i < k; i++)
        r *= (seq_t)p;
    return r;
}

/* number of distinct prime factors of x */
static int T_omega(uint64_t x)
{
    int c = 0;
    for (uint64_t p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            ++c;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) ++c;
    return c;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t d = 1;
    uint64_t idx = (uint64_t)n;
    while (d * (d + 1) / 2 < idx) d++;
    uint64_t i = idx - d * (d - 1) / 2;   /* 1..d */
    uint64_t k = d - i + 1;
    uint64_t col = i;

    uint64_t cnt = 0, m = 1;
    while (cnt < col) {
        ++m;
        if (T_omega(m) >= 2) ++cnt;
    }

    seq_t sum = 0;
    uint64_t x = m;
    for (uint64_t p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            sum += T_pw(p, k);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) sum += T_pw(x, k);
    return sum;
}
