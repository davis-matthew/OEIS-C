/*
 * A103785  Primes of the form A019565(2^n-1-k)+A019565(k) with minimum k.
 * https://oeis.org/A103785
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   search: a(n) = A019565(2^n-1-k) + A019565(k) for the least k >=
 *            0 that makes this sum prime. Both terms are built directly from
 *            the first n primes (no primorial division), and each sum is
 *            tested with Miller-Rabin
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static uint64_t *A103785_pr = NULL;
static size_t A103785_npr = 0;

static void A103785_ensure_primes(size_t cnt)
{
    uint64_t c;
    if (A103785_npr >= cnt) return;
    A103785_pr = (uint64_t *)realloc(A103785_pr, cnt * sizeof(uint64_t));
    c = (A103785_npr == 0) ? 2 : A103785_pr[A103785_npr - 1] + 1;
    while (A103785_npr < cnt) {
        bool ok = true;
        uint64_t d;
        for (d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) A103785_pr[A103785_npr++] = c;
        c++;
    }
}

/* (a + b) mod m for a, b < m, without overflow */
static seq_t A103785_addmod(seq_t a, seq_t b, seq_t m)
{
    seq_t t = m - b;
    if (a >= t) return a - t;
    return a + b;
}

/* (a * b) mod m by doubling, safe for any m below half the seq_t range */
static seq_t A103785_mulmod(seq_t a, seq_t b, seq_t m)
{
    seq_t r = 0;
    a %= m;
    while (b != 0) {
        if ((b & 1) != 0) r = A103785_addmod(r, a, m);
        a = A103785_addmod(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A103785_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A103785_mulmod(r, b, m);
        b = A103785_mulmod(b, b, m);
        e >>= 1;
    }
    return r % m;
}

static bool A103785_is_prime(seq_t x)
{
    static const unsigned small[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53,
        59, 61, 67, 71, 73, 79, 83, 89, 97
    };
    static const unsigned bases[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53
    };
    size_t i;
    seq_t d, xm1;
    int s = 0;
    if (x < 2) return false;
    for (i = 0; i < sizeof(small) / sizeof(small[0]); i++) {
        if (x == (seq_t)small[i]) return true;
        if (x % small[i] == 0) return false;
    }
    if (x < 97 * 97) return true;
    xm1 = x - 1;
    d = xm1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < sizeof(bases) / sizeof(bases[0]); i++) {
        seq_t y = A103785_powmod((seq_t)bases[i], d, x);
        int r;
        bool comp = true;
        if (y == 1 || y == xm1) continue;
        for (r = 1; r < s; r++) {
            y = A103785_mulmod(y, y, x);
            if (y == xm1) { comp = false; break; }
            if (y == 1) break;
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    idx_t k, limit, i;
    A103785_ensure_primes((size_t)n);
    limit = (n >= 63) ? (((idx_t)1 << 63) - 1) : (((idx_t)1 << n) - 1);
    for (k = 0; ; k++) {
        seq_t m = 1, c = 1, v;
        for (i = 0; i < n; i++) {
            if (i < 64 && ((k >> i) & 1ULL)) m *= (seq_t)A103785_pr[i];
            else c *= (seq_t)A103785_pr[i];
        }
        v = c + m;
        if (A103785_is_prime(v)) return v;
        if (k == limit) break;
    }
    return 0;
}
