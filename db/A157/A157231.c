/*
 * A157231  Number of primitive inequivalent oblique sublattices of square
 *          lattice of index n (equivalence and symmetry of sublattices are
 *          determined using parent lattice symmetries).
 * https://oeis.org/A157231
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = (A001615(n) - A019590(n) - 2*(A157228(n) + A157226(n) +
 *            A157230(n)))/4, where A157230(n) = (number of primitive index-n
 *            sublattices fixed by the swap (x,y)->(y,x), minus A019590(n))/2
 * Range:     u8 n <= 119, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A157231_gcd(idx_t x, idx_t y) {
    while (y) { idx_t t = x % y; x = y; y = t; }
    return x;
}

static seq_t A157231_psi(idx_t n) {
    seq_t result = 1;
    idx_t temp = n;
    for (idx_t p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            seq_t c = (seq_t)(p + 1);
            temp /= p;
            while (temp % p == 0) { temp /= p; c *= (seq_t)p; }
            result *= c;
        }
    }
    if (temp > 1) result *= (seq_t)(temp + 1);
    return result;
}

static int A157231_omega(idx_t n) {
    int w = 0;
    for (idx_t p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            w++;
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) w++;
    return w;
}

static seq_t A157231_b(idx_t n) {
    if (n <= 1) return 0;
    return ((seq_t)1) << (A157231_omega(n) - 1);
}

static seq_t A157231_226(idx_t n) {
    if (n == 1) return 0;
    seq_t r = A157231_b(n);
    if ((n & 1) == 0) r += A157231_b(n >> 1);
    return r;
}

static seq_t A157231_228(idx_t n) {
    seq_t cnt = 0;
    for (idx_t y = 2; y * y < n; y++) {
        for (idx_t x = 1; x < y; x++) {
            idx_t s = x * x + y * y;
            if (s > n) break;
            if (s == n && A157231_gcd(x, y) == 1) cnt++;
        }
    }
    return cnt;
}

/* count primitive sublattices fixed by swap; lattice = {(x,y): d | y, x = (y/d)*b mod a}, n = a*d */
static seq_t A157231_fixed(idx_t n) {
    seq_t F = 0;
    for (idx_t a = 1; a <= n; a++) {
        if (n % a) continue;
        idx_t d = n / a;
        for (idx_t b = 0; b < a; b++) {
            if (A157231_gcd(A157231_gcd(a, b), d) != 1) continue;
            /* (0,a) in L */
            if (a % d != 0) continue;
            if (((a / d) % a) * b % a != 0) continue;
            /* (d,b) in L */
            if (b % d != 0) continue;
            if (d % a != ((b / d) % a) * b % a) continue;
            F++;
        }
    }
    return F;
}

seq_t a(idx_t n) {
    seq_t fl = (n == 1 || n == 2) ? 1 : 0;
    seq_t X = (A157231_fixed(n) - fl) / 2;
    seq_t total = A157231_psi(n) - fl - 2 * (A157231_228(n) + A157231_226(n) + X);
    return total / 4;
}
