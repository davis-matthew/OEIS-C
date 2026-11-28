/*
 * A102164  Iccanobirt primes (14 of 15): Prime numbers in A102124.
 * https://oeis.org/A102164
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = A102124(A102144(n)), i.e. the primes among the terms of
 *            A102124(m) = R(R(A102124(m-1)) + R(A102124(m-2)) +
 *            A102124(m-3)), A102124(0) = 0, A102124(1) = 0, A102124(2) = 1, R
 *            = digit reversal; found by scanning A102124 and testing each
 *            term with Miller-Rabin
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   mem, reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/reverse_digits.h"
#include "../utils/mem.h"

static int A102164_mode = -1;   /* 1 = arbitrary precision, 0 = fixed width */
static seq_t A102164_half;      /* 2^(w/2) for fixed-width seq_t */

static void A102164_detect(void) {
    if (A102164_mode >= 0) return;
    seq_t x = 1;
    int w = 0;
    while (w < 300) {
        x <<= 1;
        ++w;
        if (x == 0) break;
    }
    if (x != 0) {
        A102164_mode = 1;
        A102164_half = 0;
    } else {
        A102164_mode = 0;
        seq_t h = 1;
        for (int i = 0; i < w / 2; ++i) h <<= 1;
        A102164_half = h;
    }
}

static seq_t A102164_addmod(seq_t x, seq_t y, seq_t m) {
    /* x, y < m */
    seq_t t = m - y;
    if (x >= t) return x - t;
    return x + y;
}

static seq_t A102164_mulmod(seq_t x, seq_t y, seq_t m) {
    if (A102164_mode == 1 || m <= A102164_half) return (x * y) % m;
    seq_t r = 0;
    while (y > 0) {
        if ((y & 1) != 0) r = A102164_addmod(r, x, m);
        x = A102164_addmod(x, x, m);
        y >>= 1;
    }
    return r;
}

static seq_t A102164_powmod(seq_t b, seq_t e, seq_t m) {
    seq_t r = 1 % m;
    b %= m;
    while (e > 0) {
        if ((e & 1) != 0) r = A102164_mulmod(r, b, m);
        e >>= 1;
        if (e > 0) b = A102164_mulmod(b, b, m);
    }
    return r;
}

static bool A102164_is_prime(seq_t v) {
    static const int small[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61,
        67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137,
        139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199
    };
    const int nsmall = (int)(sizeof(small) / sizeof(small[0]));
    if (v < 2) return false;
    for (int i = 0; i < nsmall; ++i) {
        if (v == small[i]) return true;
        if (v % small[i] == 0) return false;
    }
    if (v < 199 * 199) return true;

    A102164_detect();
    seq_t nm1 = v - 1;
    seq_t d = nm1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }

    /* first 13 prime bases: deterministic below 3.3e24, strong test beyond */
    for (int i = 0; i < 13; ++i) {
        seq_t x = A102164_powmod((seq_t)small[i], d, v);
        if (x == 1 || x == nm1) continue;
        bool ok = false;
        for (int r = 1; r < s; ++r) {
            x = A102164_mulmod(x, x, v);
            if (x == nm1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    static seq_t *found = NULL;
    static size_t cap = 0;
    static size_t cnt = 0;
    static bool init = false;
    static seq_t s1, s2, s3; /* A102124(i-1), A102124(i-2), A102124(i-3) */

    if (!init) {
        cap = 8;
        found = mem_new(seq_t, cap);
        if (found == NULL) return 0;
        s1 = 1; s2 = 0; s3 = 0;
        init = true;
    }

    while ((idx_t)cnt < n) {
        seq_t v = reverse_digits(reverse_digits(s1) + reverse_digits(s2) + s3);
        s3 = s2;
        s2 = s1;
        s1 = v;
        if (A102164_is_prime(v)) {
            if (cnt + 1 > cap) {
                size_t nc = cap * 2;
                seq_t *p = mem_resize(seq_t, found, nc);
                if (p == NULL) return 0;
                found = p;
                cap = nc;
            }
            found[cnt++] = v;
        }
    }
    return found[(size_t)(n - 1)];
}
