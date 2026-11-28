/*
 * A130023  Primes in A128823.
 * https://oeis.org/A130023
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) = n-th prime among A128823(k) (the sum of all
 *            k-digit Fibonacci numbers), for k = 1, 2, 3, ...; primality by
 *            trial division plus Miller-Rabin
 * Range:     u8 none, u16 n <= 1, u32 n <= 2, u64 n <= 2, u128 n <= 3,
 *            big any n
 * Validated: full, pass, 5 terms through n = 5 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A130023_primes = NULL;
static size_t A130023_cnt = 0;
static size_t A130023_cap = 0;
static bool A130023_init = false;
static bool A130023_overflow = false;
static seq_t A130023_fprev = 1;
static seq_t A130023_fcur = 1;
static seq_t A130023_thr = 10;
static seq_t A130023_sum = 0;

static seq_t A130023_addm(seq_t x, seq_t y, seq_t m)
{
    /* x, y < m */
    if (x >= m - y) return x - (m - y);
    return x + y;
}

static seq_t A130023_mulm(seq_t x, seq_t y, seq_t m)
{
#ifdef __cplusplus
    return (x * y) % m;
#else
    seq_t r = 0;
    x %= m;
    y %= m;
    while (y != 0) {
        if ((y & 1) != 0) r = A130023_addm(r, x, m);
        x = A130023_addm(x, x, m);
        y >>= 1;
    }
    return r;
#endif
}

static seq_t A130023_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A130023_mulm(r, b, m);
        e >>= 1;
        if (e != 0) b = A130023_mulm(b, b, m);
    }
    return r;
}

static bool A130023_isprime(seq_t n)
{
    static const unsigned sp[25] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,
                                    53,59,61,67,71,73,79,83,89,97};
    static const unsigned bases[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    int i, j;
    seq_t d, nm1;
    int s = 0;
    if (n < 2) return false;
    for (i = 0; i < 25; i++) {
        if (n == (seq_t)sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    if (n < (seq_t)(97 * 97)) return true;
    nm1 = n - 1;
    d = nm1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 16; i++) {
        seq_t x = A130023_powm((seq_t)bases[i], d, n);
        bool ok;
        if (x == 1 || x == nm1) continue;
        ok = false;
        for (j = 1; j < s; j++) {
            x = A130023_mulm(x, x, n);
            if (x == nm1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (!A130023_init) {
        A130023_init = true;
        A130023_overflow = false;
        A130023_fprev = 1;
        A130023_fcur = 1;
        A130023_thr = 10;
        A130023_sum = 0;
        A130023_cap = 16;
        A130023_primes = mem_new(seq_t, A130023_cap);
        A130023_cnt = 0;
    }
    while ((idx_t)A130023_cnt < n && !A130023_overflow) {
        if (A130023_fprev >= A130023_thr) {
            /* all Fibonacci numbers of this digit length have been summed */
            if (A130023_isprime(A130023_sum)) {
                if (A130023_cnt >= A130023_cap) {
                    A130023_cap *= 2;
                    A130023_primes = mem_resize(seq_t, A130023_primes, A130023_cap);
                }
                A130023_primes[A130023_cnt] = A130023_sum;
                A130023_cnt++;
            }
            A130023_sum = 0;
            {
                seq_t nt = A130023_thr * 10;
                if (nt / 10 != A130023_thr) { A130023_overflow = true; break; }
                A130023_thr = nt;
            }
            continue;
        }
        {
            seq_t ns = A130023_sum + A130023_fprev;
            if (ns < A130023_sum) { A130023_overflow = true; break; }
            A130023_sum = ns;
        }
        {
            seq_t nx = A130023_fprev + A130023_fcur;
            if (nx < A130023_fcur) { A130023_overflow = true; break; }
            A130023_fprev = A130023_fcur;
            A130023_fcur = nx;
        }
    }
    if ((idx_t)A130023_cnt < n) return (seq_t)0;
    return A130023_primes[(size_t)(n - 1)];
}
