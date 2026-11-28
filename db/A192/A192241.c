/*
 * A192241  Primes in Dana Scott's sequence (A048736).
 * https://oeis.org/A192241
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime term of A048736, where A048736(m) =
 *            10*A048736(m-3) - 10*A048736(m-6) + A048736(m-9), A048736(0..8)
 *            = 1,1,1,1,2,3,5,13,22. Search: walk A048736 and test each term
 *            (trial division + Miller-Rabin)
 * Range:     u8 n <= 6, u16 n <= 7, u32 n <= 10, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: full, pass, 18 terms through n = 18 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static seq_t *A192241_found = 0;
static size_t A192241_nf = 0, A192241_cap = 0;
static int A192241_init = 0;
static int A192241_overflow = 0;
static int A192241_big = -1;
static seq_t A192241_buf[9]; /* buf[0] = A048736(i), buf[1] = A048736(i-1), ... */
static int A192241_sp[400];
static int A192241_nsp = 0;

static int A192241_is_big(void)
{
    if (A192241_big < 0) {
        seq_t t = (seq_t)1;
        for (int i = 0; i < 9; ++i) t *= (seq_t)65536; /* 2^144 */
        A192241_big = (t != 0) ? 1 : 0;
    }
    return A192241_big;
}

static int A192241_fits63(seq_t x)
{
    seq_t y = x;
    for (int i = 0; i < 63; ++i) {
        if (y == 0) return 1;
        y >>= 1;
    }
    return y == 0;
}

static seq_t A192241_addm(seq_t a, seq_t b, seq_t m)
{
    seq_t t = m - b;
    if (a >= t) return a - t;
    return a + b;
}

static seq_t A192241_mulm(seq_t a, seq_t b, seq_t m)
{
    if (A192241_is_big()) return (a * b) % m;
    seq_t r = (seq_t)0;
    a %= m;
    while (b != 0) {
        if ((b & 1) != 0) r = A192241_addm(r, a, m);
        a = A192241_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A192241_powm(seq_t base, seq_t e, seq_t m)
{
    seq_t r = (seq_t)1;
    base %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A192241_mulm(r, base, m);
        e >>= 1;
        if (e != 0) base = A192241_mulm(base, base, m);
    }
    return r;
}

static bool A192241_mr(seq_t n, seq_t base)
{
    seq_t nm1 = n - 1;
    seq_t d = nm1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    seq_t x = A192241_powm(base, d, n);
    if (x == 1 || x == nm1) return true;
    for (int r = 1; r < s; ++r) {
        x = A192241_mulm(x, x, n);
        if (x == nm1) return true;
        if (x == 1) return false;
    }
    return false;
}

static bool A192241_isprime(seq_t v)
{
    if (v < 2) return false;
    if (A192241_fits63(v)) return is_prime_u64((uint64_t)(long long)v);
    if (A192241_nsp == 0) {
        for (int p = 2; A192241_nsp < 400; ++p) {
            int ok = 1;
            for (int q = 2; q * q <= p; ++q)
                if (p % q == 0) { ok = 0; break; }
            if (ok) A192241_sp[A192241_nsp++] = p;
        }
    }
    for (int i = 0; i < A192241_nsp; ++i)
        if (v % (seq_t)A192241_sp[i] == 0) return false;
    static const int bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; ++i)
        if (!A192241_mr(v, (seq_t)bases[i])) return false;
    return true;
}

static void A192241_push(seq_t v)
{
    if (A192241_nf == A192241_cap) {
        size_t nc = A192241_cap ? A192241_cap * 2 : 32;
        if (A192241_found) A192241_found = mem_resize(seq_t, A192241_found, nc);
        else A192241_found = mem_new(seq_t, nc);
        A192241_cap = nc;
    }
    A192241_found[A192241_nf++] = v;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (!A192241_init) {
        A192241_init = 1;
        A192241_buf[0] = (seq_t)22;
        A192241_buf[1] = (seq_t)13;
        A192241_buf[2] = (seq_t)5;
        A192241_buf[3] = (seq_t)3;
        A192241_buf[4] = (seq_t)2;
        A192241_buf[5] = (seq_t)1;
        A192241_buf[6] = (seq_t)1;
        A192241_buf[7] = (seq_t)1;
        A192241_buf[8] = (seq_t)1;
        for (int j = 8; j >= 0; --j) {
            if (j <= 4 && A192241_isprime(A192241_buf[j]))
                A192241_push(A192241_buf[j]);
        }
    }
    while ((idx_t)A192241_nf < n) {
        if (A192241_overflow) return (seq_t)0;
        seq_t cur = A192241_buf[2] * (seq_t)10
                  - A192241_buf[5] * (seq_t)10
                  + A192241_buf[8];
        /* A048736 is strictly increasing from here on; a non-increase means
           the value no longer fits in seq_t */
        if (cur <= A192241_buf[0] || cur / (seq_t)10 < A192241_buf[2] - A192241_buf[5]) {
            A192241_overflow = 1;
            return (seq_t)0;
        }
        for (int j = 8; j > 0; --j)
            A192241_buf[j] = A192241_buf[j - 1];
        A192241_buf[0] = cur;
        if (A192241_isprime(cur))
            A192241_push(cur);
    }
    return A192241_found[n - 1];
}
