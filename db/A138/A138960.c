/*
 * A138960  a(n) = smallest prime divisor of A138957(n).
 * https://oeis.org/A138960
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = smallest prime factor of A138957(n), where A138957(n) =
 *            concat(reverse(1), ..., reverse(n)); found by trial division
 *            (residues computed digit-wise in 64-bit) then Pollard rho on the
 *            cofactor
 * Range:     u8 n <= 9, u16 n <= 36, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   addmod, gcd, is_prime_seq, is_square, isqrt_seq, mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/addmod.h"
#include "../utils/is_prime_seq.h"
#include "../utils/is_square.h"
#include "../utils/isqrt_seq.h"
#include "../utils/mulmod_seq.h"

/* Builds A138957(n) in seq_t; returns false if it does not fit. */
static bool A138960_concat(idx_t n, seq_t *out)
{
    seq_t result = 0;
    for (idx_t num = 1; num <= n; ++num) {
        idx_t tmp = num;
        idx_t rev = 0;
        seq_t pow10 = 1;
        while (tmp > 0) {
            rev = rev * 10 + (tmp % 10);
            tmp /= 10;
            seq_t np = pow10 * 10;
            if (np / 10 != pow10) return false;
            pow10 = np;
        }
        seq_t t = result * pow10;
        if (t / pow10 != result) return false;
        seq_t r = (seq_t)rev;
        if ((idx_t)r != rev) return false;
        seq_t s = t + r;
        if (s < t) return false;
        result = s;
    }
    *out = result;
    return true;
}

static seq_t A138960_rho(seq_t m)
{
    for (idx_t c = 1; c < 1000; ++c) {
        seq_t cc = (seq_t)c % m;
        seq_t x = 2 % m, y = 2 % m, d = 1;
        while (d == 1) {
            x = addmod(mulmod_seq(x, x, m), cc, m);
            y = addmod(mulmod_seq(y, y, m), cc, m);
            y = addmod(mulmod_seq(y, y, m), cc, m);
            seq_t diff = (x > y) ? (x - y) : (y - x);
            if (diff == 0) break;
            d = gcd(diff, m);
        }
        if (d != 1 && d != m) return d;
    }
    return m;
}

static seq_t A138960_spf(seq_t m)
{
    if (is_prime_seq(m)) return m;
    if (is_square(m)) return A138960_spf(isqrt_seq(m));
    seq_t d = A138960_rho(m);
    if (d == m) return m;
    seq_t p = A138960_spf(d);
    seq_t q = A138960_spf(m / d);
    return p < q ? p : q;
}

seq_t a(idx_t n)
{
    if (n <= 1) return 1;

    /* per-number reversed value and digit count */
    uint64_t revs[64 * 1024];
    int digs[64 * 1024];
    idx_t cnt = n < 64 * 1024 ? n : 64 * 1024;
    for (idx_t num = 1; num <= cnt; ++num) {
        idx_t tmp = num, rev = 0;
        int d = 0;
        while (tmp > 0) { rev = rev * 10 + tmp % 10; tmp /= 10; ++d; }
        revs[num - 1] = rev;
        digs[num - 1] = d;
    }

    /* trial division using N mod d computed without forming N */
    const uint64_t LIMIT = 1000000;
    for (uint64_t d = 2; d < LIMIT; d += (d == 2 ? 1 : 2)) {
        uint64_t p10[8];
        p10[0] = 1 % d;
        for (int k = 1; k < 8; ++k) p10[k] = (p10[k - 1] * 10) % d;
        uint64_t r = 0;
        for (idx_t i = 0; i < cnt; ++i)
            r = (r * p10[digs[i]] + revs[i] % d) % d;
        if (r == 0) return (seq_t)d;
    }

    seq_t N;
    if (A138960_concat(n, &N))
        return A138960_spf(N);
    return 0;
}
