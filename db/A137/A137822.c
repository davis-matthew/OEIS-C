/*
 * A137822  First differences of A137821.
 * https://oeis.org/A137822
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A137821(n) - A137821(n-1), A137821(0) = 0; computed by a
 *            scan over k, where A137821 lists the k with Sum_{j=1..2k}
 *            Catalan(j) == 0 (mod 3)
 * Range:     u8 n <= 63, u16 n <= 499, u32 n <= 499, u64 n <= 499,
 *            u128 n <= 499, big any n
 * Validated: full, pass, 499 terms through n = 499 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const int A137822_small_bin[3][3] = {
    {1, 0, 0},
    {1, 1, 0},
    {1, 2, 1}
};

static int A137822_binom_mod3(idx_t n, idx_t k)
{
    if (k > n) return 0;
    int res = 1;
    while (n > 0 || k > 0) {
        int ni = (int)(n % 3);
        int ki = (int)(k % 3);
        if (ki > ni) return 0;
        res = (res * A137822_small_bin[ni][ki]) % 3;
        n /= 3;
        k /= 3;
    }
    return res;
}

static int A137822_catalan_mod3(idx_t n)
{
    idx_t twice = 2 * n;
    int r = A137822_binom_mod3(twice, n) - A137822_binom_mod3(twice, n + 1);
    r %= 3;
    if (r < 0) r += 3;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t count = 0;
    idx_t k = 0;
    idx_t prev = 0;
    int s = 0;
    for (;;) {
        ++k;
        s += A137822_catalan_mod3(2 * k - 1) + A137822_catalan_mod3(2 * k);
        s %= 3;
        if (s == 0) {
            ++count;
            if (count == n) return (seq_t)(k - prev);
            prev = k;
        }
    }
}
