/*
 * A242316  Prime terms in the tribonacci-like sequence A214826.
 * https://oeis.org/A242316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over b(k) = b(k-1) + b(k-2) + b(k-3), b(0) = 1, b(1) =
 *            b(2) = 4 (A214826), keeping the prime terms in order (trial
 *            division + Miller-Rabin)
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static const int A242316_small_primes[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
    73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151,
    157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 227, 229, 233,
    239, 241, 251, 257, 263, 269, 271, 277, 281, 283, 293, 307, 311, 313, 317,
    331, 337, 347, 349, 353, 359, 367, 373, 379, 383, 389, 397, 401, 409, 419,
    421, 431, 433, 439, 443, 449, 457, 461, 463, 467, 479, 487, 491, 499, 503,
    509, 521, 523, 541, 547, 557, 563, 569, 571, 577, 587, 593, 599, 601, 607,
    613, 617, 619, 631, 641, 643, 647, 653, 659, 661, 673, 677, 683, 691, 701,
    709, 719, 727, 733, 739, 743, 751, 757, 761, 769, 773, 787, 797, 809, 811,
    821, 823, 827, 829, 839, 853, 857, 859, 863, 877, 881, 883, 887, 907, 911,
    919, 929, 937, 941, 947, 953, 967, 971, 977, 983, 991, 997
};

/* (a + b) mod m for a, b < m, without overflow */
static seq_t A242316_addm(seq_t a, seq_t b, seq_t m)
{
    seq_t t = m - b;
    if (a >= t) return a - t;
    return a + b;
}

/* (a * b) mod m for a, b < m; direct when the product does not overflow */
static seq_t A242316_mulm(seq_t a, seq_t b, seq_t m)
{
    if (a == 0 || b == 0) return 0;
    seq_t p = a * b;
    if (p / b == a) return p % m;
    seq_t r = 0;
    while (b > 0) {
        if ((b & 1) != 0) r = A242316_addm(r, a, m);
        a = A242316_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A242316_powm(seq_t base, seq_t e, seq_t m)
{
    seq_t r = 1;
    base = base % m;
    while (e > 0) {
        if ((e & 1) != 0) r = A242316_mulm(r, base, m);
        e >>= 1;
        if (e > 0) base = A242316_mulm(base, base, m);
    }
    return r;
}

static bool A242316_is_prime(seq_t x)
{
    size_t np = sizeof(A242316_small_primes) / sizeof(A242316_small_primes[0]);
    if (x < 2) return false;
    for (size_t i = 0; i < np; i++) {
        int p = A242316_small_primes[i];
        if (x == p) return true;
        if ((long long)(x % p) == 0) return false;
    }
    if (x < 994009) return true; /* 997^2 */

    seq_t nm1 = x - 1;
    seq_t d = nm1;
    unsigned s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }

    static const int bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
    for (size_t i = 0; i < sizeof(bases) / sizeof(bases[0]); i++) {
        seq_t y = A242316_powm((seq_t)bases[i], d, x);
        if (y == 1 || y == nm1) continue;
        bool comp = true;
        for (unsigned r = 1; r < s; r++) {
            y = A242316_mulm(y, y, x);
            if (y == nm1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static seq_t *found = NULL;
    static size_t cap = 0;
    static size_t cnt = 0;
    static bool init = false;
    static seq_t x0, x1, x2; /* b(k-2), b(k-1), b(k) */

    if (!init) {
        x0 = 1; x1 = 4; x2 = 4; /* b(0), b(1), b(2); none prime */
        cap = 16;
        found = mem_new(seq_t, cap);
        if (found == NULL) return 0;
        cnt = 0;
        init = true;
    }

    while (cnt < (size_t)n) {
        seq_t nx = x0 + x1 + x2;
        x0 = x1; x1 = x2; x2 = nx;
        if (A242316_is_prime(nx)) {
            if (cnt + 1 > cap) {
                size_t nc = cap * 2;
                seq_t *tmp = mem_resize(seq_t, found, nc);
                if (tmp == NULL) return 0;
                found = tmp;
                cap = nc;
            }
            found[cnt++] = nx;
        }
    }
    return found[(size_t)n - 1];
}
