/*
 * A145026  Fibonacci numbers in A145025.
 * https://oeis.org/A145026
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Go through the Fibonacci numbers F >= 5 and keep F when
 *            prevprime(F) + nextprime(F) = 2*F (that is, F is in A145025).
 *            The primality test is trial division by small primes plus
 *            Miller-Rabin
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 7, u64 n <= 8, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

#define A145026_CAP 1024
#define A145026_SP_LIMIT 2000

static seq_t *A145026_terms = NULL;
static size_t A145026_cnt = 0;
static seq_t A145026_prev, A145026_cur;
static bool A145026_init = false;
static bool A145026_done = false;

static bool A145026_wide = false;   /* seq_t is arbitrary precision */
static seq_t A145026_half;          /* 2^(bits/2) for fixed widths  */

static uint32_t A145026_sp[400];
static int A145026_nsp = 0;
static uint32_t A145026_res[400];   /* F mod small primes */

static bool A145026_native_prime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t q = 3; q * q <= x; q += 2)
        if (x % q == 0) return false;
    return true;
}

static seq_t A145026_addm(seq_t a, seq_t b, seq_t m)
{
    seq_t t = m - b;
    if (a >= t) return a - t;
    return a + b;
}

static seq_t A145026_mulmod(seq_t a, seq_t b, seq_t m)
{
    if (A145026_wide || m <= A145026_half) return (a % m) * (b % m) % m;
    seq_t r = 0;
    a %= m; b %= m;
    while (b != 0) {
        if ((b & 1) != 0) r = A145026_addm(r, a, m);
        a = A145026_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A145026_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A145026_mulmod(r, b, m);
        b = A145026_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

/* Miller-Rabin test for odd x > A145026_SP_LIMIT^2 */
static bool A145026_mr(seq_t x)
{
    static const int bases[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    seq_t d = x - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 16; i++) {
        seq_t y = A145026_powmod((seq_t)bases[i], d, x);
        if (y == 1 || y == x - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            y = A145026_mulmod(y, y, x);
            if (y == x - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

/* primality of x = F + sign*d, using the residues of F */
static bool A145026_isp(seq_t x, int sign, uint64_t d)
{
    if (x < 4000000) return A145026_native_prime((uint64_t)(long long)x);
    for (int i = 0; i < A145026_nsp; i++) {
        uint64_t p = A145026_sp[i];
        uint64_t dm = d % p;
        uint64_t r = A145026_res[i];
        uint64_t v = sign > 0 ? (r + dm) % p : (r + p - dm) % p;
        if (v == 0) return false;
    }
    return A145026_mr(x);
}

static bool A145026_good(seq_t F)
{
    bool big = !(F < 4000000);
    if (big)
        for (int i = 0; i < A145026_nsp; i++)
            A145026_res[i] = (uint32_t)(long long)(F % (seq_t)A145026_sp[i]);
    for (uint64_t d = 1;; d++) {
        if (F <= d) return false;
        seq_t up = F + d;
        if (up < F) return false;  /* wrapped */
        bool lo = A145026_isp(F - d, -1, d);
        bool hi = A145026_isp(up, 1, d);
        if (lo || hi) return lo && hi;
    }
}

seq_t a(idx_t n)
{
    if (!A145026_init) {
        seq_t x = 1;
        int bits = 0;
        while (x != 0 && bits < 400) { x <<= 1; bits++; }
        A145026_wide = (bits >= 400);
        if (!A145026_wide) A145026_half = ((seq_t)1) << (bits / 2);
        for (uint32_t p = 2; p < A145026_SP_LIMIT; p++)
            if (A145026_native_prime(p)) A145026_sp[A145026_nsp++] = p;
        A145026_terms = mem_new(seq_t, A145026_CAP);
        A145026_prev = 3;
        A145026_cur = 5;
        A145026_init = true;
    }
    while (!A145026_done && A145026_cnt < (size_t)n) {
        seq_t F = A145026_cur;
        if (A145026_good(F)) {
            if (A145026_cnt >= A145026_CAP) abort();
            A145026_terms[A145026_cnt++] = F;
        }
        seq_t nx = A145026_prev + A145026_cur;
        if (nx < A145026_cur) { A145026_done = true; break; }
        A145026_prev = A145026_cur;
        A145026_cur = nx;
    }
    if (n == 0 || (size_t)n > A145026_cnt) return (seq_t)0;
    return A145026_terms[n - 1];
}
