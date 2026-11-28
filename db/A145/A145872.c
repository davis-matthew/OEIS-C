/*
 * A145872  Smallest k such that k^2+1 is divisible by A002144(n)^8.
 * https://oeis.org/A145872
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with p^8 | k^2+1, p = A002144(n); sqrt(-1) mod p
 *            found directly, Hensel-lifted to mod p^8, then k = min(r, p^8 -
 *            r)
 * Range:     u8 none, u16 none, u32 n <= 2, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mulmod_seq.h"

static bool A145872_isp(uint64_t p) {
    if (p < 2) return false;
    if (p % 2 == 0) return p == 2;
    for (uint64_t i = 3; i * i <= p; i += 2)
        if (p % i == 0) return false;
    return true;
}

static uint64_t A145872_mm(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t A145872_pw(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A145872_mm(r, b, m);
        b = A145872_mm(b, b, m);
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    uint64_t p = 5;
    while (true) {
        if (A145872_isp(p)) {
            count++;
            if (count == n) break;
        }
        p += 4;
    }
    /* sqrt(-1) mod p */
    uint64_t r0 = 0;
    for (uint64_t c = 2; c < p; c++) {
        uint64_t t = A145872_pw(c, (p - 1) / 4, p);
        if (A145872_mm(t, t, p) == p - 1) { r0 = t; break; }
    }
    uint64_t g = A145872_pw((2 * r0) % p, p - 2, p);
    seq_t M = 1;
    for (int i = 0; i < 8; i++) M *= (seq_t)p;
    seq_t r = (seq_t)r0;
    seq_t gs = (seq_t)g;
    for (int it = 0; it < 12; it++) {
        seq_t f = (mulmod_seq(r, r, M) + 1) % M;
        seq_t t = mulmod_seq(f, gs, M);
        r = (r + M - t) % M;
    }
    seq_t o = M - r;
    return r < o ? r : o;
}
