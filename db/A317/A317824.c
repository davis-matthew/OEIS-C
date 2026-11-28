/*
 * A317824  a(n) = A000422(n)^^A000422(n) (mod 10^len(A000422(n))), where ^^
 *          indicates tetration or hyper-4 (e.g., 3^^4 = 3^(3^(3^3))).
 * https://oeis.org/A317824
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   N = A000422(n); a(n) = N^^N mod 10^len(N), computed via the
 *            generalized Euler theorem along the totient chain of 2^a*5^b
 *            moduli (the tower is tall enough to be stable)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 9, u64 n <= 14, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static seq_t A317824_N(idx_t n) {
    seq_t result = 1;
    seq_t power = 10;
    for (idx_t k = 2; k <= n; k++) {
        result = (seq_t)k * power + result;
        idx_t t = k;
        while (t > 0) { power *= 10; t /= 10; }
    }
    return result;
}

static seq_t A317824_mulmod(seq_t x, seq_t y, seq_t m) {
    x %= m; y %= m;
    if (x == 0 || y == 0) return 0;
    seq_t p = x * y;
    if (p / x == y) return p % m;
    seq_t r = 0;
    while (y > 0) {
        if (y & 1) {
            if (r >= m - x) r = r - (m - x); else r = r + x;
        }
        if (x >= m - x) x = x - (m - x); else x = x + x;
        y >>= 1;
    }
    return r;
}

static seq_t A317824_powmod(seq_t b, seq_t e, seq_t m) {
    seq_t r = 1 % m;
    b %= m;
    while (e > 0) {
        if (e & 1) r = A317824_mulmod(r, b, m);
        e >>= 1;
        if (e > 0) b = A317824_mulmod(b, b, m);
    }
    return r;
}

static seq_t A317824_modval(int a, int b) {
    seq_t r = 1;
    for (int i = 0; i < a; i++) r *= 2;
    for (int i = 0; i < b; i++) r *= 5;
    return r;
}

seq_t a(idx_t n) {
    seq_t N = A317824_N(n);
    int L = 0;
    { seq_t t = N; while (t > 0) { L++; t /= 10; } }
    if (L == 0) L = 1;

    /* chain of moduli exponents (2^a * 5^b), from 10^L down to 1 */
    int cap = 4 * L + 16;
    int *ea = (int *)malloc(sizeof(int) * (size_t)cap);
    int *eb = (int *)malloc(sizeof(int) * (size_t)cap);
    int cnt = 0;
    int ca = L, cb = L;
    ea[cnt] = ca; eb[cnt] = cb; cnt++;
    while (ca > 0 || cb > 0) {
        if (cb > 0) { ca += 1; cb -= 1; }
        else { ca -= 1; }
        ea[cnt] = ca; eb[cnt] = cb; cnt++;
    }
    /* last entry is modulus 1 */
    seq_t v = 0;
    for (int i = cnt - 2; i >= 0; i--) {
        seq_t m = A317824_modval(ea[i], eb[i]);
        seq_t ph = A317824_modval(ea[i + 1], eb[i + 1]);
        v = A317824_powmod(N, v + ph, m);
    }
    free(ea);
    free(eb);
    return v;
}
