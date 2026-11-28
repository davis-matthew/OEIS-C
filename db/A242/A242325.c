/*
 * A242325  Prime terms in the tribonacci-like sequence A214827.
 * https://oeis.org/A242325
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th prime term (with multiplicity) of b(k) =
 *            b(k-1) + b(k-2) + b(k-3), b(0) = 1, b(1) = b(2) = 5; primality
 *            by small-prime trial division + Miller-Rabin
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 11, u64 n <= 14, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A242325_small_primes[200];
static int A242325_nsmall = 0;

static void A242325_init_small(void)
{
    if (A242325_nsmall) return;
    char comp[1000];
    int i, j;
    for (i = 0; i < 1000; i++) comp[i] = 0;
    for (i = 2; i < 1000; i++) {
        if (comp[i]) continue;
        if (A242325_nsmall < 200) A242325_small_primes[A242325_nsmall++] = i;
        for (j = i * i; j < 1000; j += i) comp[j] = 1;
    }
}

/* Detect arbitrary-precision seq_t: 1 shifted 140 times stays nonzero */
static int A242325_big = -1;
static bool A242325_is_big(void)
{
    if (A242325_big < 0) {
        seq_t t = (seq_t)1;
        int i;
        for (i = 0; i < 140; i++) t <<= 1;
        A242325_big = (t != 0) ? 1 : 0;
    }
    return A242325_big == 1;
}

static seq_t A242325_addmod(seq_t x, seq_t y, seq_t m)
{
    /* x, y < m; no overflow */
    if (x >= m - y) return x - (m - y);
    return x + y;
}

static seq_t A242325_mulmod(seq_t x, seq_t y, seq_t m)
{
    if (A242325_is_big()) return (x * y) % m;
    seq_t r = (seq_t)0;
    x %= m;
    y %= m;
    while (y != 0) {
        if ((y & 1) != 0) r = A242325_addmod(r, x, m);
        x = A242325_addmod(x, x, m);
        y >>= 1;
    }
    return r;
}

static seq_t A242325_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = (seq_t)1;
    b %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A242325_mulmod(r, b, m);
        e >>= 1;
        if (e != 0) b = A242325_mulmod(b, b, m);
    }
    return r;
}

static bool A242325_is_prime(seq_t x)
{
    int i;
    A242325_init_small();
    if (x < 2) return false;
    for (i = 0; i < A242325_nsmall; i++) {
        seq_t p = (seq_t)A242325_small_primes[i];
        if (x == p) return true;
        if (x % p == 0) return false;
    }
    /* x > 997^... at least > 997 here, and has no factor < 1000 */
    if (x < (seq_t)1000000) return true;

    seq_t d = x - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }

    static const int bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (i = 0; i < 12; i++) {
        seq_t y = A242325_powmod((seq_t)bases[i], d, x);
        if (y == 1 || y == x - 1) continue;
        int r;
        bool ok = false;
        for (r = 1; r < s; r++) {
            y = A242325_mulmod(y, y, x);
            if (y == x - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    seq_t x0 = (seq_t)1; /* b(k-3) */
    seq_t x1 = (seq_t)5; /* b(k-2) */
    seq_t x2 = (seq_t)5; /* b(k-1) */
    idx_t count = 0;

    /* b(0) = 1 is not prime; b(1) = b(2) = 5 are both prime */
    if (A242325_is_prime(x1)) {
        count++;
        if (count == n) return x1;
    }
    if (A242325_is_prime(x2)) {
        count++;
        if (count == n) return x2;
    }
    for (;;) {
        seq_t x3 = x0 + x1 + x2;
        x0 = x1;
        x1 = x2;
        x2 = x3;
        if (A242325_is_prime(x3)) {
            count++;
            if (count == n) return x3;
        }
    }
}
