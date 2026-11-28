/*
 * A078810  a(n) = A078218(n)/n.
 * https://oeis.org/A078810
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A078218(n)/n, where A078218(n) is the smallest multiple
 *            of n starting with the concatenated divisors of n; computed by
 *            digit-wise long division of the candidate by n (search for the
 *            suffix length k)
 * Range:     u8 n <= 9, u16 n <= 11, u32 n <= 35, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static void A078810_feed(seq_t *q, uint64_t *rem, uint64_t n, int digit) {
    uint64_t r = *rem * 10 + (uint64_t)digit;
    *q = *q * 10 + (seq_t)(r / n);
    *rem = r % n;
}

seq_t a(idx_t n)
{
    seq_t q = 0;
    uint64_t rem = 0;
    if (n == 0) return 0;

    for (uint64_t d = 1; d <= n; ++d) {
        if (n % d != 0) continue;
        int buf[24];
        int len = 0;
        uint64_t t = d;
        while (t) { buf[len++] = (int)(t % 10); t /= 10; }
        for (int i = len - 1; i >= 0; --i)
            A078810_feed(&q, &rem, n, buf[i]);
    }

    /* find smallest k with x_k < 10^k, x_k = (-rem*10^k) mod n */
    int k = 0;
    uint64_t p10mod = 1 % n;
    uint64_t p10 = 1;
    uint64_t x = 0;
    while (1) {
        /* compute (rem * p10mod) % n safely */
        unsigned __int128 prod = (unsigned __int128)rem * p10mod;
        uint64_t m = (uint64_t)(prod % n);
        x = (n - m) % n;
        if (k >= 19 || x < p10) break;
        p10mod = (uint64_t)(((unsigned __int128)p10mod * 10) % n);
        p10 *= 10;
        k++;
    }

    int xd[24];
    for (int i = 0; i < k; ++i) { xd[i] = (int)(x % 10); x /= 10; }
    for (int i = k - 1; i >= 0; --i)
        A078810_feed(&q, &rem, n, xd[i]);

    return q;
}
