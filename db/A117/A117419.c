/*
 * A117419  Column 1 of triangle A117418; also row sums of triangle A117418;
 *          also column 0 of the matrix square of triangle A117418.
 * https://oeis.org/A117419
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T = A117418 is given by T(n,0)
 *            = T(n,n) = 1, T(n,2c+1) = Sum_{j=0..n-2c-1}
 *            T(n-c-1,c+j)*T(c+j,c), T(n,2c) = Sum_{j=0..n-2c}
 *            T(n-c,c+j)*T(c-1+j,c-1). Fixed-width builds compute T directly
 *            in seq_t. The arbitrary-precision build computes T modulo 60-bit
 *            primes and...
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 16, u64 n <= 27, u128 n <= 47,
 *            big n <= 648
 * Validated: full, timeout, 649 terms through n = 648 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

typedef unsigned __int128 A117419_u128;

static seq_t *A117419_cache = NULL;
static size_t A117419_cnt = 0;

static uint64_t A117419_mulmod(uint64_t x, uint64_t y, uint64_t p)
{
    return (uint64_t)(((A117419_u128)x * y) % p);
}

static uint64_t A117419_powmod(uint64_t b, uint64_t e, uint64_t p)
{
    uint64_t r = 1 % p;
    b %= p;
    while (e) {
        if (e & 1) r = A117419_mulmod(r, b, p);
        b = A117419_mulmod(b, b, p);
        e >>= 1;
    }
    return r;
}

/* dot product mod p (p < 2^60): products < 2^120, so 256 fit in 128 bits */
static uint64_t A117419_dot(const uint64_t *x, const uint64_t *y, size_t len, uint64_t p)
{
    uint64_t res = 0;
    size_t i = 0;
    while (i < len) {
        size_t end = (len - i > 256) ? i + 256 : len;
        A117419_u128 acc0 = 0, acc1 = 0;
        for (; i + 1 < end; i += 2) {
            acc0 += (A117419_u128)x[i] * y[i];
            acc1 += (A117419_u128)x[i + 1] * y[i + 1];
        }
        if (i < end) { acc0 += (A117419_u128)x[i] * y[i]; ++i; }
        acc0 += acc1;
        res = (uint64_t)((acc0 % p + res) % p);
    }
    return res;
}

static void A117419_pass(size_t R, uint64_t p, uint64_t *rowbuf, uint64_t *colbuf,
                         const size_t *coloff, uint64_t *rsum)
{
    for (size_t m = 0; m <= R; ++m) {
        uint64_t *row = rowbuf + m * (m + 1) / 2;
        uint64_t s = 0;
        for (size_t k = 0; k <= m; ++k) {
            uint64_t v;
            if (k == 0 || k == m) {
                v = 1;
            } else {
                size_t c = k / 2;
                if (k & 1) {
                    size_t r = m - c - 1;
                    v = A117419_dot(rowbuf + r * (r + 1) / 2 + c, colbuf + coloff[c], r - c + 1, p);
                } else {
                    size_t r = m - c;
                    v = A117419_dot(rowbuf + r * (r + 1) / 2 + c, colbuf + coloff[c - 1], r - c + 1, p);
                }
            }
            row[k] = v;
            colbuf[coloff[k] + (m - k)] = v;
            s += v;
            if (s >= p) s -= p;
        }
        rsum[m] = s;
    }
}

seq_t a(idx_t n)
{
    if ((size_t)n < A117419_cnt) return A117419_cache[n];

    size_t R = (size_t)n;
    if (R < 16) R = 16;
    size_t tot = (R + 1) * (R + 2) / 2;

    seq_t x = 1;
    for (int i = 0; i < 160; ++i) x = x + x;
    bool big = (x != 0);

    seq_t *V = mem_new(seq_t, R + 1);

    if (!big) {
        seq_t *T = mem_new(seq_t, tot);
        for (size_t m = 0; m <= R; ++m) {
            size_t base = m * (m + 1) / 2;
            seq_t rs = 0;
            for (size_t k = 0; k <= m; ++k) {
                seq_t s = 0;
                if (k == 0 || k == m) {
                    s = 1;
                } else {
                    size_t c = k / 2;
                    if (k & 1) {
                        size_t r = m - c - 1, rb = r * (r + 1) / 2;
                        for (size_t i = c; i <= r; ++i)
                            s += T[rb + i] * T[i * (i + 1) / 2 + c];
                    } else {
                        size_t r = m - c, rb = r * (r + 1) / 2;
                        for (size_t i = c; i <= r; ++i)
                            s += T[rb + i] * T[(i - 1) * i / 2 + c - 1];
                    }
                }
                T[base + k] = s;
                rs += s;
            }
            V[m] = rs;
        }
        mem_free(T);
    } else {
        uint64_t *rowbuf = (uint64_t *)malloc(tot * sizeof(uint64_t));
        uint64_t *colbuf = (uint64_t *)malloc(tot * sizeof(uint64_t));
        size_t *coloff = (size_t *)malloc((R + 1) * sizeof(size_t));
        uint64_t *rs = (uint64_t *)malloc((R + 1) * sizeof(uint64_t));
        unsigned char *zc = (unsigned char *)calloc(R + 1, 1);
        size_t off = 0;
        for (size_t c = 0; c <= R; ++c) { coloff[c] = off; off += R - c + 1; }

        seq_t M = 1;
        uint64_t p = ((uint64_t)1 << 60) + 1;
        for (;;) {
            do { p -= 2; } while (!is_prime_u64(p));
            A117419_pass(R, p, rowbuf, colbuf, coloff, rs);
            uint64_t Mm = (uint64_t)(M % (seq_t)p);
            uint64_t inv = A117419_powmod(Mm, p - 2, p);
            bool done = true;
            for (size_t m = 0; m <= R; ++m) {
                if (zc[m] >= 2) continue;
                uint64_t vm = (uint64_t)(V[m] % (seq_t)p);
                uint64_t d = rs[m] >= vm ? rs[m] - vm : rs[m] + p - vm;
                uint64_t t = A117419_mulmod(d, inv, p);
                if (t) { V[m] += M * (seq_t)t; zc[m] = 0; }
                else zc[m]++;
                if (zc[m] < 2) done = false;
            }
            M *= (seq_t)p;
            if (done) break;
        }
        free(rowbuf); free(colbuf); free(coloff); free(rs); free(zc);
    }

    if (A117419_cache) mem_free(A117419_cache);
    A117419_cache = V;
    A117419_cnt = R + 1;
    return A117419_cache[n];
}
