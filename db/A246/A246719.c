/*
 * A246719  Smallest natural number m for which there are exactly n distinct
 *          values k such that 0 < k < m^2 and 2^k - 1 is divisible by m^2.
 * https://oeis.org/A246719
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least odd m such that floor((m^2-1)/ord_{m^2}(2)) = n;
 *            found by an incremental search over odd m
 * Range:     u8 n <= 10, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static uint64_t A246719_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A246719_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A246719_mulmod(r, b, m);
        b = A246719_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static uint64_t A246719_count(uint64_t m)
{
    uint64_t M = m * m;
    uint64_t lcm = 1;
    uint64_t x = m;
    uint64_t p;
    for (p = 3; p * p <= x || x > 1; p += 2) {
        uint64_t pp, e = 0;
        if (p * p > x) p = x;
        if (x % p) continue;
        while (x % p == 0) { x /= p; e++; }
        {
            uint64_t pe = 1, i;
            uint64_t qs[64], qe[64];
            size_t nq = 0, j;
            uint64_t y = p - 1, q, order;
            for (i = 0; i < 2 * e; i++) pe *= p;
            order = (pe / p) * (p - 1);
            for (q = 2; q * q <= y; q++) {
                if (y % q == 0) {
                    qs[nq] = q; qe[nq] = 0;
                    while (y % q == 0) { y /= q; qe[nq]++; }
                    nq++;
                }
            }
            if (y > 1) { qs[nq] = y; qe[nq] = 1; nq++; }
            qs[nq] = p; qe[nq] = 2 * e - 1; nq++;
            for (j = 0; j < nq; j++) {
                uint64_t qq = qs[j];
                while (order % qq == 0) {
                    uint64_t cand = order / qq;
                    if (A246719_powmod(2, cand, pe) == 1) order = cand;
                    else break;
                }
            }
            {
                uint64_t a = order, b = lcm;
                while (b) { uint64_t t = a % b; a = b; b = t; }
                lcm = (lcm / a) * order;
            }
        }
        (void)pp;
        if (x == 1) break;
    }
    return (M - 1) / lcm;
}

#define A246719_CACHE 2048

seq_t a(idx_t n)
{
    static uint64_t first[A246719_CACHE];
    static uint64_t next_m = 1;
    if (n < A246719_CACHE) {
        while (first[n] == 0) {
            uint64_t c = A246719_count(next_m);
            if (c < A246719_CACHE && first[c] == 0) first[c] = next_m;
            next_m += 2;
        }
        return (seq_t)first[n];
    } else {
        uint64_t m;
        for (m = 1;; m += 2) {
            if (A246719_count(m) == (uint64_t)n) return (seq_t)m;
        }
    }
}
