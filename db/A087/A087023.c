/*
 * A087023  Maximal exponent in prime factorization of n-th cyclic number.
 * https://oeis.org/A087023
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more, hard
 * Formula:   a(n) = A051903(A004042(n+1)) = max exponent of
 *            10^(k-1)*(10^(p-1)-1)/p, where p = A001913(n) and 10^(k-1) <= p
 *            < 10^k. Only primes q that can occur squared are checked: 2 and
 *            5 (exponent k-1); 3 (exponent 2 + v_3(p-1)); odd primes q | p-1
 *            (by LTE, v_q(10^m-1) = v_q(10^d-1) + v_q(m/d) with d = ord...
 * Range:     u8 n <= 51, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   is_prime_u64, mulmod_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mulmod_u128.h"

static uint64_t A087023_powmod64(uint64_t b, uint64_t e, uint64_t m)
{
    unsigned __int128 r = 1 % m, x = b % m;
    while (e) {
        if (e & 1) r = (r * x) % m;
        x = (x * x) % m;
        e >>= 1;
    }
    return (uint64_t)r;
}

static unsigned __int128 A087023_powmod128(unsigned __int128 b, uint64_t e,
                                           unsigned __int128 m)
{
    unsigned __int128 r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = mulmod_u128(r, b, m);
        b = mulmod_u128(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A087023_full_reptend(uint64_t p)
{
    uint64_t m = p - 1, q;
    if (p == 2 || p == 5 || !is_prime_u64(p)) return false;
    for (q = 2; q * q <= m; q++) {
        if (m % q == 0) {
            if (A087023_powmod64(10, (p - 1) / q, p) == 1) return false;
            while (m % q == 0) m /= q;
        }
    }
    if (m > 1 && A087023_powmod64(10, (p - 1) / m, p) == 1) return false;
    return true;
}

static uint64_t *A087023_fr = NULL;
static size_t A087023_len = 0, A087023_cap = 0;
static uint64_t A087023_next = 7;

static uint64_t A087023_get_fr(size_t i)
{
    while (A087023_len <= i) {
        if (A087023_full_reptend(A087023_next)) {
            if (A087023_len == A087023_cap) {
                A087023_cap = A087023_cap ? A087023_cap * 2 : 256;
                A087023_fr = (uint64_t *)realloc(A087023_fr,
                                A087023_cap * sizeof(uint64_t));
            }
            A087023_fr[A087023_len++] = A087023_next;
        }
        A087023_next += 2;
    }
    return A087023_fr[i];
}

/* exponent of prime q in 10^m - 1 */
static unsigned A087023_vq(uint64_t q, uint64_t m)
{
    unsigned v = 0;
    unsigned __int128 mod = q;
    unsigned __int128 lim = ~(unsigned __int128)0;
    lim /= q;
    for (;;) {
        if (A087023_powmod128(10, m, mod) != 1) break;
        v++;
        if (mod > lim) break;
        mod *= q;
    }
    return v;
}

seq_t a(idx_t n)
{
    uint64_t p, m, t, q, r;
    unsigned best, v;
    static const uint64_t wief[2] = { 487ULL, 56598313ULL };
    int i;

    if (n < 1) return (seq_t)0;
    p = A087023_get_fr((size_t)(n - 1));
    m = p - 1;

    /* power of 10 prefix: exponent of 2 and 5 is k-1 */
    best = 0;
    r = 1;
    while (r <= p / 10) { r *= 10; best++; }

    /* q = 3 */
    v = A087023_vq(3, m);
    if (v > best) best = v;

    /* odd primes q != 3, 5 dividing m */
    t = m;
    while (t % 2 == 0) t /= 2;
    for (q = 3; q * q <= t; q += 2) {
        if (t % q == 0) {
            while (t % q == 0) t /= q;
            if (q != 3 && q != 5) {
                v = A087023_vq(q, m);
                if (q == p && v > 0) v--;
                if (v > best) best = v;
            }
        }
    }
    if (t > 1 && t != 3 && t != 5) {
        v = A087023_vq(t, m);
        if (t == p && v > 0) v--;
        if (v > best) best = v;
    }

    /* base-10 Wieferich primes */
    for (i = 0; i < 2; i++) {
        q = wief[i];
        v = A087023_vq(q, m);
        if (q == p && v > 0) v--;
        if (v > best) best = v;
    }

    return (seq_t)best;
}
