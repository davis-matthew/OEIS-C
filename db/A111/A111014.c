/*
 * A111014  Primes in the sequence A015519.
 * https://oeis.org/A111014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search -- iterate A015519(k) = 2*A015519(k-1) + 7*A015519(k-2),
 *            A015519(0) = 0, A015519(1) = 1, and return the n-th term that is
 *            prime (only prime k are tested: A015519 is a divisibility
 *            sequence; primality by trial division plus Miller-Rabin)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 5, u128 n <= 6,
 *            big any n
 * Validated: full, pass, 9 terms through n = 9 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

/* true when seq_t is the arbitrary-precision type (2^130 does not wrap to 0) */
static bool A111014_is_big(void)
{
    seq_t x = 1;
    for (int i = 0; i < 130; ++i)
        x = x * 2;
    return x != 0;
}

static bool A111014_big;

static seq_t A111014_mulmod(seq_t a, seq_t b, seq_t m)
{
    if (A111014_big)
        return (a * b) % m;
    /* fixed width: double-and-add, no overflow (a, b < m) */
    seq_t r = 0;
    while (b > 0) {
        if (b % 2 == 1) {
            if (r >= m - a) r = r - (m - a); else r = r + a;
        }
        b = b / 2;
        if (b > 0) {
            if (a >= m - a) a = a - (m - a); else a = a + a;
        }
    }
    return r;
}

static seq_t A111014_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1 % m;
    b = b % m;
    while (e > 0) {
        if (e % 2 == 1) r = A111014_mulmod(r, b, m);
        e = e / 2;
        if (e > 0) b = A111014_mulmod(b, b, m);
    }
    return r;
}

static bool A111014_is_prime(seq_t v)
{
    static const unsigned small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31,
                                     37, 41, 43, 47, 53, 59, 61, 67, 71, 73,
                                     79, 83, 89, 97};
    const int ns = (int)(sizeof(small) / sizeof(small[0]));
    if (v < 2) return false;
    for (int i = 0; i < ns; ++i) {
        if (v == (seq_t)small[i]) return true;
        if (v % small[i] == 0) return false;
    }
    if (v < (seq_t)(97 * 97)) return true;
    for (unsigned p = 101; p < 2000; p += 2) {
        if (v % p == 0) return false;
    }
    seq_t d = v - 1;
    int s = 0;
    while (d % 2 == 0) { d = d / 2; ++s; }
    for (int i = 0; i < 16; ++i) {
        seq_t base = (seq_t)small[i];
        seq_t x = A111014_powmod(base, d, v);
        if (x == 1 || x == v - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = A111014_mulmod(x, x, v);
            if (x == v - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static bool A111014_small_prime(idx_t k)
{
    if (k < 2) return false;
    for (idx_t d = 2; d * d <= k; ++d)
        if (k % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    A111014_big = A111014_is_big();
    seq_t prev2 = 0;   /* A015519(k-2) */
    seq_t prev1 = 1;   /* A015519(k-1) */
    idx_t count = 0;
    for (idx_t k = 2; k < 1000000; ++k) {
        seq_t t1 = (seq_t)2 * prev1;
        if (t1 / 2 != prev1) return 0;          /* overflow */
        seq_t t2 = (seq_t)7 * prev2;
        if (t2 / 7 != prev2) return 0;          /* overflow */
        seq_t cur = t1 + t2;
        if (cur < t1) return 0;                 /* overflow */
        prev2 = prev1;
        prev1 = cur;
        if (A111014_small_prime(k) && A111014_is_prime(cur)) {
            ++count;
            if (count == n) return cur;
        }
    }
    return 0;
}
