/*
 * A103382  Primes in A103372.
 * https://oeis.org/A103382
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th prime among A103372(k), k >= 1, where A103372(k) =
 *            A103372(k-4) + A103372(k-5), A103372(1..5) = 1. The code walks
 *            the recurrence and tests each new distinct value for primality
 *            (trial division by small primes, then Miller-Rabin)
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 16, u64 n <= 22, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 50 terms through n = 50 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A103382_found = NULL;
static idx_t A103382_count = 0;
static idx_t A103382_cap = 0;
static seq_t A103382_w[5];
static seq_t A103382_last;
static int A103382_init = 0;
static int A103382_overflow = 0;
static int A103382_big = 0;   /* 1 if seq_t is arbitrary precision */

static const unsigned A103382_sp[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
    73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151,
    157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 227, 229, 233,
    239, 241, 251, 257, 263, 269, 271, 277, 281, 283, 293, 307, 311, 313, 317,
    331, 337, 347, 349, 353, 359, 367, 373, 379, 383, 389, 397, 401, 409, 419,
    421, 431, 433, 439, 443, 449, 457, 461, 463, 467, 479, 487, 491, 499
};
#define A103382_NSP ((int)(sizeof(A103382_sp) / sizeof(A103382_sp[0])))

static seq_t A103382_addmod(seq_t x, seq_t y, seq_t m)
{
    /* x, y < m; overflow-safe */
    seq_t t = m - y;
    if (x >= t) return x - t;
    return x + y;
}

static seq_t A103382_mulmod(seq_t x, seq_t y, seq_t m)
{
    if (A103382_big) return (x * y) % m;
    seq_t r = 0;
    x %= m;
    y %= m;
    while (y != 0) {
        if ((y & 1) != 0) r = A103382_addmod(r, x, m);
        x = A103382_addmod(x, x, m);
        y >>= 1;
    }
    return r;
}

static seq_t A103382_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1 % m;
    b %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A103382_mulmod(r, b, m);
        e >>= 1;
        if (e != 0) b = A103382_mulmod(b, b, m);
    }
    return r;
}

static bool A103382_mr(seq_t v, seq_t d, int s, unsigned base)
{
    seq_t bb = (seq_t)base % v;
    if (bb == 0) return true;
    seq_t x = A103382_powmod(bb, d, v);
    seq_t vm1 = v - 1;
    if (x == 1 || x == vm1) return true;
    for (int r = 1; r < s; ++r) {
        x = A103382_mulmod(x, x, v);
        if (x == vm1) return true;
        if (x == 1) return false;
    }
    return false;
}

static bool A103382_is_prime(seq_t v)
{
    if (v < 2) return false;
    for (int i = 0; i < A103382_NSP; ++i) {
        if (v == (seq_t)A103382_sp[i]) return true;
        if (v % A103382_sp[i] == 0) return false;
    }
    /* v > 499 and no factor <= 499: prime if v < 499^2 */
    if (v < (seq_t)249001) return true;
    seq_t d = v - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const unsigned bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41};
    for (int i = 0; i < 13; ++i)
        if (!A103382_mr(v, d, s, bases[i])) return false;
    return true;
}

static void A103382_step(void)
{
    seq_t v = A103382_w[0] + A103382_w[1];
    if (v < A103382_w[4]) {           /* wrapped around: seq_t exhausted */
        A103382_overflow = 1;
        return;
    }
    A103382_w[0] = A103382_w[1];
    A103382_w[1] = A103382_w[2];
    A103382_w[2] = A103382_w[3];
    A103382_w[3] = A103382_w[4];
    A103382_w[4] = v;
    if (v != A103382_last) {
        A103382_last = v;
        if (A103382_is_prime(v)) {
            if (A103382_count >= A103382_cap) {
                idx_t nc = A103382_cap ? A103382_cap * 2 : 32;
                seq_t *t = mem_resize(seq_t, A103382_found, nc);
                if (t == NULL) { A103382_overflow = 1; return; }
                A103382_found = t;
                A103382_cap = nc;
            }
            A103382_found[A103382_count++] = v;
        }
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (!A103382_init) {
        seq_t t = 1;
        for (int i = 0; i < 140; ++i) t = t * 2;
        A103382_big = (t != 0);
        for (int i = 0; i < 5; ++i) A103382_w[i] = (seq_t)1;
        A103382_last = (seq_t)1;
        A103382_init = 1;
    }
    while (A103382_count < n && !A103382_overflow)
        A103382_step();
    if (A103382_count < n) return (seq_t)0;
    return A103382_found[n - 1];
}
