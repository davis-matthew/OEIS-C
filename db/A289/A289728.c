/*
 * A289728  Primes of the form k!6-8, where k!6 is the sextuple factorial
 *          number (A085158).
 * https://oeis.org/A289728
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: for odd k >= 6, compute k!6 = k*(k-6)*(k-12)*...
 *            (A085158) incrementally and keep k!6 - 8 when it is prime
 *            (Miller-Rabin test)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 10, u128 n <= 18,
 *            big any n
 * Validated: full, pass, 26 terms through n = 26 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define A289728_MAXT 4096

static seq_t A289728_vals[A289728_MAXT];
static size_t A289728_cnt = 0;
static idx_t A289728_next = 6;
static seq_t A289728_cur[6];
static bool A289728_init = false;
static bool A289728_done = false;
static bool A289728_bounded = true;   /* native unsigned type (wraps) vs big integer */

static seq_t A289728_mulmod(seq_t x, seq_t y, seq_t m)
{
    if (!A289728_bounded) return (x * y) % m;
    {
        seq_t r = (seq_t)0;
        x %= m;
        y %= m;
        while (y > (seq_t)0) {
            if ((y & (seq_t)1) != (seq_t)0) {
                if (r >= m - x) r = r - (m - x); else r = r + x;
            }
            y >>= 1;
            if (y > (seq_t)0) {
                if (x >= m - x) x = x - (m - x); else x = x + x;
            }
        }
        return r;
    }
}

static seq_t A289728_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = (seq_t)1 % m;
    b %= m;
    while (e > (seq_t)0) {
        if ((e & (seq_t)1) != (seq_t)0) r = A289728_mulmod(r, b, m);
        e >>= 1;
        if (e > (seq_t)0) b = A289728_mulmod(b, b, m);
    }
    return r;
}

/* SHARED_HELPER: Miller-Rabin primality test on seq_t (fast for big integers) */
static bool A289728_isprime(seq_t v)
{
    static const unsigned smallp[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,
        53,59,61,67,71,73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,
        151,157,163,167,173,179,181,191,193,197,199};
    static const unsigned bases[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    size_t i;
    seq_t d, vm1;
    int s = 0;
    if (v < (seq_t)2) return false;
    for (i = 0; i < sizeof(smallp) / sizeof(smallp[0]); i++) {
        if (v == (seq_t)smallp[i]) return true;
        if (v % (seq_t)smallp[i] == (seq_t)0) return false;
    }
    vm1 = v - (seq_t)1;
    d = vm1;
    while ((d & (seq_t)1) == (seq_t)0) { d >>= 1; s++; }
    for (i = 0; i < sizeof(bases) / sizeof(bases[0]); i++) {
        seq_t b = (seq_t)bases[i] % v;
        seq_t x;
        int r;
        bool ok = false;
        if (b == (seq_t)0) continue;
        x = A289728_powmod(b, d, v);
        if (x == (seq_t)1 || x == vm1) continue;
        for (r = 1; r < s; r++) {
            x = A289728_mulmod(x, x, v);
            if (x == vm1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (!A289728_init) {
        seq_t z = (seq_t)0;
        seq_t m1 = z - (seq_t)1;
        A289728_bounded = (m1 > z);
        A289728_cur[0] = (seq_t)1;
        A289728_cur[1] = (seq_t)1;
        A289728_cur[2] = (seq_t)2;
        A289728_cur[3] = (seq_t)3;
        A289728_cur[4] = (seq_t)4;
        A289728_cur[5] = (seq_t)5;
        A289728_init = true;
    }
    while (!A289728_done && A289728_cnt < (size_t)n && A289728_cnt < A289728_MAXT
           && A289728_next < 100000) {
        idx_t k = A289728_next++;
        int r = (int)(k % 6);
        seq_t old = A289728_cur[r];
        seq_t nv = old * (seq_t)k;
        if (A289728_bounded && nv / (seq_t)k != old) {
            A289728_done = true;
            break;
        }
        A289728_cur[r] = nv;
        if ((k & 1) == 0) continue;
        if (nv <= (seq_t)9) continue;
        {
            seq_t v = nv - (seq_t)8;
            if (A289728_isprime(v)) {
                A289728_vals[A289728_cnt] = v;
                A289728_cnt++;
            }
        }
    }
    if (n >= 1 && (size_t)n <= A289728_cnt) return A289728_vals[n - 1];
    return (seq_t)0;
}
