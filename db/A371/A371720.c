/*
 * A371720  a(n) = m^^m mod 10^len(m), where m = A038399(n) and ^^ indicates
 *          tetration or hyper-4.
 * https://oeis.org/A371720
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = m^^m mod 10^len(m), m = A038399(n) (concatenation
 *            F(n)..F(1)), len(m) = number of digits of m; tetration reduced
 *            via Euler's theorem along the totient chain of 10^len (all
 *            moduli 2^a*5^b, m coprime to 10)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 7, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   mulmod_seq, num_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/num_digits.h"
#include "../utils/mulmod_seq.h"

static seq_t A038399_fib(idx_t n) {
    if (n <= 2) return (seq_t)1;
    seq_t f1 = 1, f2 = 1, f3;
    for (idx_t i = 3; i <= n; ++i) {
        f3 = f1 + f2;
        f1 = f2;
        f2 = f3;
    }
    return f2;
}

static seq_t A038399_pow10(idx_t e) {
    seq_t res = 1;
    while (e) {
        res *= 10;
        e--;
    }
    return res;
}

static seq_t A038399_a(idx_t n) {
    if (n < 1) return 0;
    seq_t result = A038399_fib(1);
    if (n == 1) return result;
    for (idx_t i = 2; i <= n; ++i) {
        idx_t d = (idx_t)num_digits(result);
        seq_t shift = A038399_pow10(d);
        result = A038399_fib(i) * shift + result;
    }
    return result;
}

static seq_t A371720_p25(int a, int b) {
    seq_t r = 1;
    for (int i = 0; i < a; ++i) r *= 2;
    for (int i = 0; i < b; ++i) r *= 5;
    return r;
}

static seq_t A371720_powmod(seq_t base, seq_t e, seq_t M) {
    seq_t r = 1 % M;
    base = base % M;
    while (e > 0) {
        if ((e & 1) != 0) r = mulmod_seq(r, base, M);
        base = mulmod_seq(base, base, M);
        e >>= 1;
    }
    return r;
}

/* m^^(huge) mod 2^a*5^b */
static seq_t A371720_tet(seq_t m, int a, int b) {
    if (a == 0 && b == 0) return 0;
    seq_t M = A371720_p25(a, b);
    int na = a, nb = b;
    if (na >= 1) na -= 1;
    if (nb >= 1) { na += 2; nb -= 1; }
    seq_t e = A371720_tet(m, na, nb);
    return A371720_powmod(m, e, M);
}

seq_t a(idx_t n)
{
    seq_t m = A038399_a(n);
    int L = num_digits(m);
    return A371720_tet(m, L, L);
}
