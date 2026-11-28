/*
 * A082769  a(n) = smallest palindromic prime that begins with A082768(n), or
 *          0 if no such number exists.
 * https://oeis.org/A082769
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   search; a(n) = smallest palindromic prime whose decimal
 *            expansion begins with A082768(n), found by enumerating
 *            palindromes of increasing length that start with A082768(n)
 * Range:     u8 n <= 3, u16 n <= 24, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_seq.h"

static seq_t A082769_lead(idx_t n)
{
    seq_t r = (seq_t)n;
    seq_t p = 1;
    while (r > 4 * p) {
        r -= 4 * p;
        p *= 10;
    }
    seq_t q = (r - 1) / p;
    seq_t off = (r - 1) % p;
    seq_t d = 1;
    if (q == 1) d = 3;
    else if (q == 2) d = 7;
    else if (q == 3) d = 9;
    return d * p + off;
}

static seq_t A082769_build(seq_t h, bool odd)
{
    seq_t x = h;
    seq_t t = odd ? h / 10 : h;
    while (t > 0) {
        x = x * 10 + t % 10;
        t /= 10;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t m = A082769_lead(n);
    int d = 0;
    {
        seq_t x = m;
        while (x > 0) { d++; x /= 10; }
    }
    for (int L = d;; L++) {
        bool odd = (L & 1) != 0;
        if (!odd && L != 2) continue;
        int H = (L + 1) / 2;
        int extra = L - d;
        seq_t sh = 1;
        for (int i = 0; i < extra; i++) sh *= 10;
        if (H >= d) {
            int k = H - d;
            seq_t pk = 1;
            for (int i = 0; i < k; i++) pk *= 10;
            seq_t lo = m * pk;
            for (seq_t t = 0; t < pk; t++) {
                seq_t p = A082769_build(lo + t, odd);
                if (is_prime_seq(p)) return p;
            }
        } else {
            seq_t dv = 1;
            for (int i = 0; i < d - H; i++) dv *= 10;
            seq_t p = A082769_build(m / dv, odd);
            if (p / sh == m && is_prime_seq(p)) return p;
        }
    }
}
