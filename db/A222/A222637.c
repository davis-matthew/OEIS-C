/*
 * A222637  Squarefree part of the total number of arrangements of a set with
 *          n elements.
 * https://oeis.org/A222637
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = core(A000522(n)), where A000522(n) = n*A000522(n-1) + 1,
 *            A000522(0) = 1; core is computed by trial division, then
 *            Miller-Rabin and Pollard-Brent rho on the cofactor
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 20, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A222637_B 200000u

static seq_t A000522_a(idx_t n) {
    seq_t result = 1;
    for (idx_t i = 1; i <= n; i++) {
        result = (seq_t)i * result + 1;
    }
    return result;
}

static seq_t A222637_addm(seq_t a, seq_t b, seq_t m) {
    seq_t t = m - b;
    return a >= t ? a - t : a + b;
}

static seq_t A222637_mulm(seq_t a, seq_t b, seq_t m) {
    a %= m;
    b %= m;
    if (a == 0 || b == 0) return 0;
    seq_t p = a * b;
    if (p / a == b) return p % m;
    seq_t r = 0;
    while (b > 0) {
        if ((b & 1) != 0) r = A222637_addm(r, a, m);
        a = A222637_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A222637_powm(seq_t base, seq_t e, seq_t m) {
    seq_t r = 1 % m;
    base %= m;
    while (e > 0) {
        if ((e & 1) != 0) r = A222637_mulm(r, base, m);
        base = A222637_mulm(base, base, m);
        e >>= 1;
    }
    return r;
}

static seq_t A222637_gcd(seq_t a, seq_t b) {
    while (b != 0) {
        seq_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static bool A222637_mr(seq_t n) {
    static const unsigned bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    seq_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    for (int i = 0; i < 12; i++) {
        seq_t x = A222637_powm((seq_t)bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A222637_mulm(x, x, n);
            if (x == n - 1) {
                comp = false;
                break;
            }
        }
        if (comp) return false;
    }
    return true;
}

static seq_t A222637_isqrt(seq_t m) {
    if (m < 2) return m;
    seq_t x = m;
    seq_t q = m / x;
    seq_t y = x / 2 + q / 2 + ((x % 2) + (q % 2)) / 2;
    while (y < x) {
        x = y;
        q = m / x;
        y = x / 2 + q / 2 + ((x % 2) + (q % 2)) / 2;
    }
    return x;
}

static seq_t A222637_f(seq_t x, seq_t c, seq_t n) {
    return A222637_addm(A222637_mulm(x, x, n), c, n);
}

/* Pollard-Brent rho with an iteration cap; returns 0 on failure */
static seq_t A222637_rho(seq_t n) {
    for (unsigned c0 = 1; c0 <= 4; c0++) {
        seq_t c = (seq_t)c0;
        seq_t y = 2, x = 2, ys = 2, g = 1, q = 1;
        unsigned long r = 1, total = 0;
        const unsigned long limit = 1UL << 18;
        const unsigned long mstep = 128;
        while (g == 1 && total < limit) {
            x = y;
            for (unsigned long i = 0; i < r; i++) y = A222637_f(y, c, n);
            unsigned long k = 0;
            while (k < r && g == 1) {
                ys = y;
                unsigned long lim = (r - k < mstep) ? r - k : mstep;
                for (unsigned long i = 0; i < lim; i++) {
                    y = A222637_f(y, c, n);
                    seq_t diff = x > y ? x - y : y - x;
                    q = A222637_mulm(q, diff, n);
                }
                g = A222637_gcd(q, n);
                k += lim;
                total += lim;
            }
            r *= 2;
        }
        if (g == n || g == 0) {
            g = 1;
            unsigned long cnt = 0;
            while (g == 1 && cnt < limit) {
                ys = A222637_f(ys, c, n);
                seq_t diff = x > ys ? x - ys : ys - x;
                g = A222637_gcd(diff, n);
                cnt++;
            }
        }
        if (g != 1 && g != n && g != 0) return g;
    }
    return 0;
}

static void A222637_push(seq_t **v, size_t *cnt, size_t *cap, seq_t x) {
    if (*cnt >= *cap) {
        size_t nc = (*cap) * 2 + 16;
        *v = mem_resize(seq_t, *v, nc);
        *cap = nc;
    }
    (*v)[*cnt] = x;
    (*cnt)++;
}

/* r > 1 has no prime factor <= B */
static void A222637_handle(seq_t r, seq_t **v, size_t *cnt, size_t *cap) {
    if (r == 1) return;
    seq_t B = (seq_t)A222637_B;
    if (r / B < B) {
        A222637_push(v, cnt, cap, r);
        return;
    }
    if (A222637_mr(r)) {
        A222637_push(v, cnt, cap, r);
        return;
    }
    seq_t s = A222637_isqrt(r);
    if (s * s == r) return;
    seq_t d = A222637_rho(r);
    if (d == 0) {
        A222637_push(v, cnt, cap, r);
        return;
    }
    A222637_handle(d, v, cnt, cap);
    A222637_handle(r / d, v, cnt, cap);
}

seq_t a(idx_t n) {
    seq_t m = A000522_a(n);
    seq_t res = 1;
    idx_t d = 2;
    bool done = false;
    for (;;) {
        if (d > A222637_B) break;
        seq_t sd = (seq_t)d;
        if (sd > m / sd) {
            done = true;
            break;
        }
        int e = 0;
        while (m % sd == 0) {
            m /= sd;
            e ^= 1;
        }
        if (e) res *= sd;
        d += (d == 2) ? 1 : 2;
    }
    if (done) {
        if (m > 1) res *= m;
        return res;
    }
    if (m == 1) return res;
    size_t cnt = 0, cap = 16;
    seq_t *v = mem_new(seq_t, 16);
    A222637_handle(m, &v, &cnt, &cap);
    for (size_t i = 1; i < cnt; i++) {
        seq_t key = v[i];
        size_t j = i;
        while (j > 0 && v[j - 1] > key) {
            v[j] = v[j - 1];
            j--;
        }
        v[j] = key;
    }
    size_t i = 0;
    while (i < cnt) {
        size_t j = i;
        while (j < cnt && v[j] == v[i]) j++;
        if (((j - i) & 1) == 1) res *= v[i];
        i = j;
    }
    mem_free(v);
    return res;
}
