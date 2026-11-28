/*
 * A130159  A054525 * A000069.
 * https://oeis.org/A130159
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} mu(n/d) * A000069(d), where A000069(d) =
 *            2*(d-1) + [A000120(d-1) is even]
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A130159_mu(idx_t m)
{
    int res = 1;
    idx_t p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0)
                return 0;
            res = -res;
        }
    }
    if (m > 1)
        res = -res;
    return res;
}

static seq_t A130159_odious(idx_t d)
{
    idx_t m = d - 1;
    idx_t x = m;
    int parity = 0;
    while (x) {
        parity ^= (int)(x & 1);
        x >>= 1;
    }
    seq_t r = (seq_t)m;
    r = r * 2;
    if (!parity)
        r += 1;
    return r;
}

static void A130159_add(idx_t n, idx_t d, seq_t *pos, seq_t *neg)
{
    int mu = A130159_mu(n / d);
    if (mu > 0)
        *pos += A130159_odious(d);
    else if (mu < 0)
        *neg += A130159_odious(d);
}

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    idx_t i;
    for (i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            A130159_add(n, i, &pos, &neg);
            idx_t j = n / i;
            if (j != i)
                A130159_add(n, j, &pos, &neg);
        }
    }
    return pos - neg;
}
