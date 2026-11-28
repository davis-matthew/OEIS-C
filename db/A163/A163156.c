/*
 * A163156  Primes which are 3 less than some Golden Rectangle Number.
 * https://oeis.org/A163156
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over k >= 3 for primes of the form A001654(k) - 3 =
 *            F(k)*F(k+1) - 3, a(n) = n-th such prime (Miller-Rabin test)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A163156_width(void) {
    /* number of bits in seq_t, or 0 if it is (effectively) unbounded */
    static int w = -1;
    if (w >= 0) return w;
    seq_t t = 1;
    int b = 0;
    while (t != 0 && b < 300) { t = t + t; b++; }
    w = (t == 0) ? b : 0;
    return w;
}

static seq_t A163156_mulmod(seq_t x, seq_t y, seq_t m) {
    int w = A163156_width();
    x %= m; y %= m;
    if (w == 0) return (x * y) % m;
    {
        seq_t half = 1;
        for (int i = 0; i < w / 2; i++) half = half + half;
        if (m <= half) return (x * y) % m;
    }
    /* double-and-add, no overflow since x,y < m < 2^w */
    seq_t r = 0;
    while (y != 0) {
        if ((y & 1) != 0) {
            if (r >= m - x) r = r - (m - x); else r = r + x;
        }
        if (x >= m - x) x = x - (m - x); else x = x + x;
        y >>= 1;
    }
    return r;
}

static seq_t A163156_powmod(seq_t b, seq_t e, seq_t m) {
    seq_t r = 1 % m;
    b %= m;
    while (e != 0) {
        if ((e & 1) != 0) r = A163156_mulmod(r, b, m);
        e >>= 1;
        if (e != 0) b = A163156_mulmod(b, b, m);
    }
    return r;
}

static bool A163156_is_prime(seq_t x) {
    static const unsigned sp[] = {
        2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,
        101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,181,191,
        193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,
        293,307,311,313,317,331,337,347,349,353,359,367,373,379,383,389,397,401,
        409,419,421,431,433,439,443,449,457,461,463,467,479,487,491,499,503,509,
        521,523,541,547,557,563,569,571,577,587,593,599,601,607,613,617,619,631,
        641,643,647,653,659,661,673,677,683,691,701,709,719,727,733,739,743,751,
        757,761,769,773,787,797,809,811,821,823,827,829,839,853,857,859,863,877,
        881,883,887,907,911,919,929,937,941,947,953,967,971,977,983,991,997};
    const unsigned np = sizeof(sp) / sizeof(sp[0]);
    if (x < 2) return false;
    for (unsigned i = 0; i < np; i++) {
        if (x == (seq_t)sp[i]) return true;
        if (x % sp[i] == 0) return false;
    }
    if (x < (seq_t)(997u * 997u)) return true;
    seq_t d = x - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    const unsigned nb = 16; /* bases 2..53: deterministic below 3.3e24 */
    for (unsigned i = 0; i < nb; i++) {
        seq_t base = (seq_t)sp[i];
        seq_t y = A163156_powmod(base, d, x);
        if (y == 1 || y == x - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            y = A163156_mulmod(y, y, x);
            if (y == x - 1) { comp = false; break; }
            if (y == 1) break;
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    seq_t fp = 0, fc = 1; /* fp = F(j), fc = F(j+1) */
    idx_t count = 0;
    for (idx_t j = 0;; j++) {
        if (j >= 3) {
            seq_t x = fp * fc - 3;
            if (A163156_is_prime(x)) {
                count++;
                if (count == n) return x;
            }
        }
        seq_t nx = fp + fc;
        fp = fc;
        fc = nx;
    }
}
