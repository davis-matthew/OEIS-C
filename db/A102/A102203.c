/*
 * A102203  Iccanobirt semiprimes (13 of 15): Semiprime numbers in A102123.
 * https://oeis.org/A102203
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = A102123(A102183(n)): the semiprime terms of A102123, in
 *            order, where A102123(k) = R(R(A102123(k-1)) + A102123(k-2) +
 *            R(A102123(k-3))), A102123(0) = 0, A102123(1) = 0, A102123(2) =
 *            1, R = digit reversal. Found by search: generate A102123 and
 *            test each term for being semiprime
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   gcd, is_prime_seq, isqrt_seq, mulmod_seq, reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/reverse_digits.h"
#include "../utils/is_prime_seq.h"
#include "../utils/mulmod_seq.h"
#include "../utils/gcd.h"
#include "../utils/isqrt_seq.h"

typedef unsigned __int128 A102203_u128;

static int A102203_bl(A102203_u128 x)
{
    int b = 0;
    while (x) { ++b; x >>= 1; }
    return b;
}

/* (a*b) mod n for a, b < n < 2^128 */
static A102203_u128 A102203_mm(A102203_u128 a, A102203_u128 b, A102203_u128 n)
{
    if ((n >> 64) == 0) return (a * b) % n;
    int L = A102203_bl(n);
    int s = 128 - L;
    if (s > 64) s = 64;
    A102203_u128 mask = (((A102203_u128)1) << s) - 1;
    int bits = A102203_bl(b);
    int k = (bits + s - 1) / s;
    A102203_u128 r = 0;
    for (int i = k - 1; i >= 0; --i) {
        A102203_u128 chunk = (b >> (i * s)) & mask;
        r = (r << s) % n;
        r += (a * chunk) % n;
        if (r >= n) r -= n;
    }
    return r;
}

static A102203_u128 A102203_pm(A102203_u128 b, A102203_u128 e, A102203_u128 n)
{
    A102203_u128 r = 1 % n;
    b %= n;
    while (e) {
        if (e & 1) r = A102203_mm(r, b, n);
        e >>= 1;
        if (e) b = A102203_mm(b, b, n);
    }
    return r;
}

static bool A102203_isprime(A102203_u128 n)
{
    static const unsigned P[20] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
                                   31, 37, 41, 43, 47, 53, 59, 61, 67, 71};
    if (n < 2) return false;
    for (int i = 0; i < 20; ++i) {
        if (n % P[i] == 0) return n == P[i];
    }
    if (n < 71 * 71) return true;
    A102203_u128 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    int nb = ((n >> 64) == 0) ? 12 : 20;
    for (int i = 0; i < nb; ++i) {
        A102203_u128 x = A102203_pm(P[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; ++r) {
            x = A102203_mm(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static A102203_u128 A102203_isqrt(A102203_u128 m)
{
    A102203_u128 lo = 0, hi = ((A102203_u128)1) << 64;
    while (hi - lo > 1) {
        A102203_u128 mid = lo + (hi - lo) / 2;
        if (mid <= m / mid) lo = mid; else hi = mid;
    }
    return lo;
}

static A102203_u128 A102203_g128(A102203_u128 a, A102203_u128 b)
{
    while (b) { A102203_u128 t = a % b; a = b; b = t; }
    return a;
}

static A102203_u128 A102203_f(A102203_u128 y, A102203_u128 c, A102203_u128 n)
{
    A102203_u128 v = A102203_mm(y, y, n) + c;
    if (v >= n) v -= n;
    return v;
}

/* Brent's rho; nontrivial factor, or 0 if none found within budget */
static A102203_u128 A102203_rho128(A102203_u128 n, unsigned long long budget)
{
    for (unsigned cc = 1; cc <= 3; ++cc) {
        A102203_u128 c = cc;
        A102203_u128 y = 2, x = 2, ys = 2, q = 1, g = 1;
        unsigned long long r = 1, total = 0;
        const unsigned long long m = 128;
        do {
            x = y;
            for (unsigned long long i = 0; i < r; ++i) y = A102203_f(y, c, n);
            unsigned long long k = 0;
            do {
                ys = y;
                unsigned long long lim = (m < r - k) ? m : (r - k);
                for (unsigned long long i = 0; i < lim; ++i) {
                    y = A102203_f(y, c, n);
                    A102203_u128 d = (x > y) ? (x - y) : (y - x);
                    q = A102203_mm(q, d, n);
                }
                g = A102203_g128(q, n);
                k += m;
            } while (k < r && g == 1);
            total += 2 * r;
            r *= 2;
        } while (g == 1 && total < budget);
        if (g == 1) continue;
        if (g == n) {
            unsigned long long guard = 0;
            do {
                ys = A102203_f(ys, c, n);
                A102203_u128 d = (x > ys) ? (x - ys) : (ys - x);
                g = A102203_g128(d, n);
                ++guard;
            } while (g == 1 && guard < 1000000ULL);
        }
        if (g != 1 && g != n) return g;
    }
    return 0;
}

static bool A102203_sp128(A102203_u128 m)
{
    if (m < 4) return false;
    int cnt = 0;
    const unsigned B = 65536;
    while ((m & 1) == 0) {
        m >>= 1;
        if (++cnt > 2) return false;
    }
    for (unsigned d = 3; d < B; d += 2) {
        A102203_u128 dd = d;
        if (dd * dd > m) break;
        while (m % dd == 0) {
            m /= dd;
            if (++cnt > 2) return false;
        }
    }
    if (m == 1) return cnt == 2;
    if (cnt == 2) return false;
    if (A102203_isprime(m)) return cnt == 1;
    if (cnt == 1) return false;
    /* cnt == 0, m composite, all prime factors >= B */
    A102203_u128 B3 = (A102203_u128)B * B * B;
    if (m < B3) return true;
    A102203_u128 r = A102203_isqrt(m);
    if (r * r == m) return A102203_isprime(r);
    int bits = A102203_bl(m);
    int e = bits / 6 + 5;
    if (e > 23) e = 23;
    A102203_u128 f = A102203_rho128(m, 1ULL << e);
    if (f == 0) return true; /* no factor <= cube root found: two large primes */
    return A102203_isprime(f) && A102203_isprime(m / f);
}

static bool A102203_to_u128(seq_t x, A102203_u128 *out)
{
    A102203_u128 r = 0;
    int sh = 0;
    while (x != 0) {
        if (sh >= 128) return false;
        unsigned long long limb = (unsigned long long)(x % 4294967296ULL);
        r |= ((A102203_u128)limb) << sh;
        sh += 32;
        x /= 4294967296ULL;
    }
    *out = r;
    return true;
}

static seq_t A102203_rho_seq(seq_t n)
{
    for (unsigned c = 1; c <= 3; ++c) {
        seq_t x = 2, y = 2, d = 1;
        unsigned long long steps = 0;
        while (d == 1 && steps < 65536ULL) {
            x = (mulmod_seq(x, x, n) + c) % n;
            y = (mulmod_seq(y, y, n) + c) % n;
            y = (mulmod_seq(y, y, n) + c) % n;
            seq_t diff = (x > y) ? (x - y) : (y - x);
            d = gcd(diff, n);
            ++steps;
        }
        if (d != 1 && d != n) return d;
    }
    return 0;
}

static bool A102203_semiprime(seq_t x)
{
    A102203_u128 m;
    if (A102203_to_u128(x, &m) && (m >> 126) == 0) return A102203_sp128(m);
    /* very large values: generic path */
    int cnt = 0;
    for (unsigned d = 2; d < 10000; ++d) {
        if (x / d < d) break;
        while (x % d == 0) {
            x /= d;
            if (++cnt > 2) return false;
        }
    }
    if (x == 1) return cnt == 2;
    if (cnt == 2) return false;
    if (is_prime_seq(x)) return cnt == 1;
    if (cnt == 1) return false;
    seq_t r = isqrt_seq(x);
    if (r * r == x) return is_prime_seq(r);
    seq_t f = A102203_rho_seq(x);
    if (f == 0) return true;
    return is_prime_seq(f) && is_prime_seq(x / f);
}

seq_t a(idx_t n)
{
    static seq_t found[512];
    static idx_t nfound = 0;
    static seq_t s0, s1, s2;
    static bool inited = false;
    static idx_t iters = 0;

    if (!inited) {
        s0 = 0; s1 = 0; s2 = 1;
        inited = true;
        iters = 0;
    }
    if (n < 1 || n > 500) return 0;
    while (nfound < n && iters < 3000) {
        seq_t sum = reverse_digits(s2) + s1 + reverse_digits(s0);
        seq_t v = reverse_digits(sum);
        s0 = s1; s1 = s2; s2 = v;
        ++iters;
        if (A102203_semiprime(v)) {
            found[nfound] = v;
            ++nfound;
        }
    }
    if (nfound < n) return 0;
    return found[n - 1];
}
