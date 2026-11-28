/*
 * A241661  Primes in A001630.
 * https://oeis.org/A241661
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among the Tetranacci numbers A001630
 *            (A001630(k) =
 *            A001630(k-1)+A001630(k-2)+A001630(k-3)+A001630(k-4),
 *            A001630(0)=A001630(1)=0, A001630(2)=1, A001630(3)=2), searched
 *            in order with Miller-Rabin
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 4, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mulmod_seq.h"

static seq_t A241661_powmod(seq_t b, seq_t e, seq_t m) {
    seq_t r = 1;
    b = b % m;
    while (e > 0) {
        if ((e & 1) != 0) r = mulmod_seq(r, b, m);
        b = mulmod_seq(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A241661_isprime(seq_t n) {
    static const unsigned bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == (seq_t)bases[i]) return true;
        if (n % (seq_t)bases[i] == 0) return false;
    }
    seq_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        seq_t x = A241661_powmod((seq_t)bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = mulmod_seq(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    seq_t v0 = 0, v1 = 0, v2 = 1, v3 = 2;
    idx_t count = 0;
    /* v3 is the current tetranacci term, starting at index 3 (value 2) */
    for (;;) {
        if (A241661_isprime(v3)) {
            count++;
            if (count == n) return v3;
        }
        seq_t vn = v0 + v1 + v2 + v3;
        v0 = v1; v1 = v2; v2 = v3; v3 = vn;
    }
}
