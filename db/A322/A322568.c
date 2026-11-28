/*
 * A322568  Integers k such that the least prime factor of 2^k - 1 is not in
 *          A122094.
 * https://oeis.org/A322568
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over odd composite k. Let B = min over primes p | k of
 *            the least prime factor of 2^p-1 (any such factor has prime order
 *            p). Then k is a term iff 2^k-1 has a prime factor q < B. Such a
 *            q has composite order d | k, so q == 1 (mod 2d) and q == +-1
 *            (mod 8). Candidate q are searched by arithmet...
 * Range:     u8 n <= 2, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define A322568_STEPS 4000000ULL

static uint64_t A322568_mm(uint64_t a, uint64_t b, uint64_t m)
{
    if (m <= 0xFFFFFFFFULL) return (a * b) % m;
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A322568_pw(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A322568_mm(r, b, m);
        b = A322568_mm(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A322568_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = A322568_pw(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A322568_mm(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

/* smallest q == 1 (mod 2d), q == +-1 (mod 8), q < bound, with 2^d == 1 (mod q);
   0 if none found (search capped). */
static uint64_t A322568_search(uint64_t d, uint64_t bound)
{
    uint64_t step = 2 * d;
    uint64_t lim = bound;
    uint64_t capq = 1 + step * A322568_STEPS;
    if (capq < lim) lim = capq;
    for (uint64_t q = step + 1; q < lim; q += step) {
        uint64_t r = q & 7;
        if (r != 1 && r != 7) continue;
        if (A322568_pw(2, d, q) == 1) return q;
    }
    return 0;
}

static bool A322568_ok(uint64_t k)
{
    if (A322568_isprime(k)) return false;
    uint64_t B = UINT64_MAX;
    /* prime divisors ascending */
    for (uint64_t p = 3; p <= k; p += 2) {
        if (k % p || !A322568_isprime(p)) continue;
        uint64_t cand = 0;
        if (p <= 63 && A322568_isprime((1ULL << p) - 1))
            cand = (1ULL << p) - 1;
        else
            cand = A322568_search(p, B);
        if (cand && cand < B) B = cand;
    }
    /* composite divisors */
    for (uint64_t d = 9; d <= k; d += 2) {
        if (k % d || A322568_isprime(d)) continue;
        if (A322568_search(d, B)) return true;
    }
    return false;
}

#define A322568_MAX 20000
static uint64_t A322568_cache[A322568_MAX];
static size_t A322568_len = 0;
static uint64_t A322568_next = 3;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A322568_len < (size_t)n && A322568_len < A322568_MAX) {
        uint64_t k = A322568_next;
        A322568_next += 2;
        if (A322568_ok(k)) A322568_cache[A322568_len++] = k;
    }
    return (seq_t)A322568_cache[n - 1];
}
