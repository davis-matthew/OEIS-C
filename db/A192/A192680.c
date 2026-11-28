/*
 * A192680  Floor-Sqrt transform of Sylvester continuants (A002801).
 * https://oeis.org/A192680
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(A002801(n))), with A002801(n) =
 *            (2*n-1)*A002801(n-1) - (n-1)*A002801(n-2), A002801(0) =
 *            A002801(1) = 1
 * Range:     u8 n <= 7, u16 n <= 10, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A192680_L 16   /* 512-bit fixed-width limbs for narrow builds */

/* ---------- arbitrary-precision (class) build: plain seq_t path ---------- */

static seq_t A192680_A002801(idx_t n) {
    if (n <= 1) return 1;
    seq_t prev_prev = 1;
    seq_t prev = 1;
    for (idx_t i = 2; i <= n; i++) {
        seq_t i_seq = (seq_t)i;
        seq_t current = (2 * i_seq - 1) * prev - (i_seq - 1) * prev_prev;
        prev_prev = prev;
        prev = current;
    }
    return prev;
}

static seq_t A192680_isqrt(seq_t x) {
    seq_t res = 0;
    seq_t bit = 1;
    while (bit <= x / 4) bit <<= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

/* ---------- fixed-width build: 512-bit limb arithmetic ---------- */

static void A192680_mul_small(uint32_t *d, const uint32_t *s, uint32_t k) {
    uint64_t carry = 0;
    for (int i = 0; i < A192680_L; i++) {
        uint64_t t = (uint64_t)s[i] * k + carry;
        d[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A192680_sub(uint32_t *d, const uint32_t *x, const uint32_t *y) {
    uint64_t borrow = 0;
    for (int i = 0; i < A192680_L; i++) {
        uint64_t t = (uint64_t)x[i] - (uint64_t)y[i] - borrow;
        d[i] = (uint32_t)t;
        borrow = (t >> 63) & 1;
    }
}

static int A192680_cmp(const uint32_t *x, const uint32_t *y) {
    for (int i = A192680_L - 1; i >= 0; i--) {
        if (x[i] != y[i]) return x[i] > y[i] ? 1 : -1;
    }
    return 0;
}

/* r has A192680_L/2 limbs; out has A192680_L limbs */
static void A192680_square(uint32_t *out, const uint32_t *r) {
    for (int i = 0; i < A192680_L; i++) out[i] = 0;
    for (int i = 0; i < A192680_L / 2; i++) {
        uint64_t carry = 0;
        for (int j = 0; j < A192680_L / 2; j++) {
            uint64_t t = (uint64_t)r[i] * r[j] + out[i + j] + carry;
            out[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
        out[i + A192680_L / 2] = (uint32_t)carry;
    }
}

static seq_t A192680_narrow(idx_t n) {
    uint32_t pp[A192680_L], p[A192680_L], t1[A192680_L], t2[A192680_L];
    for (int i = 0; i < A192680_L; i++) { pp[i] = 0; p[i] = 0; }
    pp[0] = 1; p[0] = 1;
    for (idx_t i = 2; i <= n; i++) {
        A192680_mul_small(t1, p, (uint32_t)(2 * i - 1));
        A192680_mul_small(t2, pp, (uint32_t)(i - 1));
        for (int k = 0; k < A192680_L; k++) pp[k] = p[k];
        A192680_sub(p, t1, t2);
    }
    /* integer square root bit by bit */
    uint32_t res[A192680_L / 2], sq[A192680_L];
    for (int i = 0; i < A192680_L / 2; i++) res[i] = 0;
    for (int b = 16 * A192680_L - 1; b >= 0; b--) {
        res[b / 32] |= (uint32_t)1 << (b % 32);
        A192680_square(sq, res);
        if (A192680_cmp(sq, p) > 0) res[b / 32] &= ~((uint32_t)1 << (b % 32));
    }
    seq_t r = 0;
    for (int i = A192680_L / 2 - 1; i >= 0; i--) {
        for (int s = 24; s >= 0; s -= 8) {
            r = (seq_t)(r * 256 + (seq_t)((res[i] >> s) & 0xFF));
        }
    }
    return r;
}

static int A192680_is_big(void) {
    static int big = -1;
    if (big < 0) {
        seq_t x = 1;
        for (int i = 0; i < 600; i++) x = (seq_t)(x * 2);
        big = (x != 0) ? 1 : 0;
    }
    return big;
}

seq_t a(idx_t n) {
    if (A192680_is_big()) return A192680_isqrt(A192680_A002801(n));
    return A192680_narrow(n);
}
