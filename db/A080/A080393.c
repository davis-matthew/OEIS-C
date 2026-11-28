/*
 * A080393  a(n) is the smallest integer such that A080383(a(n)) = n.
 * https://oeis.org/A080393
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = min{ m >= 0 : A080383(m) = n }, found by searching m
 *            upward. A080383(m) counts j <= m with C(m,j) | C(m,floor(m/2)).
 *            For j < k = floor(m/2) this is tested one prime at a time with
 *            Legendre's formula, using C(m,k)/C(m,j) = [(m-k+1)...(m-j)] /
 *            [(j+1)...k]. Primes p in (m/3, k] cut the candid...
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 20, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

static uint32_t *A080393_spf = NULL;
static uint32_t *A080393_mark = NULL;
static uint32_t A080393_stamp = 0;
static uint64_t A080393_lim = 0;

static void A080393_ensure(uint64_t L)
{
    if (A080393_lim >= L) return;
    uint64_t nl = L;
    if (nl < 2 * A080393_lim) nl = 2 * A080393_lim;
    if (nl < 65536) nl = 65536;
    free(A080393_spf);
    free(A080393_mark);
    A080393_spf = (uint32_t *)calloc((size_t)(nl + 1), sizeof(uint32_t));
    A080393_mark = (uint32_t *)calloc((size_t)(nl + 1), sizeof(uint32_t));
    A080393_stamp = 0;
    for (uint64_t i = 2; i <= nl; ++i) {
        if (A080393_spf[i] == 0) {
            A080393_spf[i] = (uint32_t)i;
            if (i <= nl / i)
                for (uint64_t x = i * i; x <= nl; x += i)
                    if (A080393_spf[x] == 0) A080393_spf[x] = (uint32_t)i;
        }
    }
    A080393_lim = nl;
}

static uint32_t A080393_next_stamp(void)
{
    if (++A080393_stamp == 0) {
        memset(A080393_mark, 0, (size_t)(A080393_lim + 1) * sizeof(uint32_t));
        A080393_stamp = 1;
    }
    return A080393_stamp;
}

static uint64_t A080393_leg(uint64_t x, uint64_t q)
{
    uint64_t r = 0;
    while (x) { x /= q; r += x; }
    return r;
}

/* primes of C(m,j) come from m-j+1..m */
static bool A080393_ok_small(uint64_t m, uint64_t k, uint64_t j)
{
    uint32_t st = A080393_next_stamp();
    for (uint64_t i = m - j + 1; i <= m; ++i) {
        uint64_t x = i;
        while (x > 1) {
            uint64_t q = A080393_spf[x];
            while (x % q == 0) x /= q;
            if (A080393_mark[q] != st) {
                A080393_mark[q] = st;
                uint64_t lm = A080393_leg(m, q);
                uint64_t vj = lm - A080393_leg(j, q) - A080393_leg(m - j, q);
                uint64_t vk = lm - A080393_leg(k, q) - A080393_leg(m - k, q);
                if (vj > vk) return false;
            }
        }
    }
    return true;
}

/* (j+1)...k must divide (m-k+1)...(m-j) */
static bool A080393_ok_ratio(uint64_t m, uint64_t k, uint64_t j)
{
    uint32_t st = A080393_next_stamp();
    for (uint64_t i = j + 1; i <= k; ++i) {
        uint64_t x = i;
        while (x > 1) {
            uint64_t q = A080393_spf[x];
            while (x % q == 0) x /= q;
            if (A080393_mark[q] != st) {
                A080393_mark[q] = st;
                uint64_t vb = A080393_leg(k, q) - A080393_leg(j, q);
                uint64_t vt = A080393_leg(m - j, q) - A080393_leg(m - k, q);
                if (vb > vt) return false;
            }
        }
    }
    return true;
}

static bool A080393_check(uint64_t m, uint64_t k, uint64_t j)
{
    if (j <= k - j) return A080393_ok_small(m, k, j);
    return A080393_ok_ratio(m, k, j);
}

static uint64_t A080393_count(uint64_t m)
{
    if (m == 0) return 1;
    A080393_ensure(m + 1);
    uint64_t k = m / 2;
    uint64_t base = (m % 2 == 0) ? 1 : 2;
    uint64_t c = 0;
    uint64_t fp[8];
    int nf = 0;
    if (m >= 64) {
        for (uint64_t p = k; p >= 2 && 3 * p > m && nf < 8; --p)
            if (A080393_spf[p] == p) fp[nf++] = p;
    }
    if (nf == 0) {
        for (uint64_t j = 0; j < k; ++j)
            if (A080393_check(m, k, j)) ++c;
        return 2 * c + base;
    }
    uint64_t p1 = fp[0];
    uint64_t r1 = m - 2 * p1;
    for (int pass = 0; pass < 2; ++pass) {
        uint64_t lo, hi; /* [lo, hi) */
        if (pass == 0) { lo = 0; hi = (r1 + 1 < k) ? r1 + 1 : k; }
        else { lo = p1; hi = k; }
        for (uint64_t j = lo; j < hi; ++j) {
            bool ok = true;
            for (int f = 0; f < nf; ++f)
                if (j % fp[f] > m % fp[f]) { ok = false; break; }
            if (ok && A080393_check(m, k, j)) ++c;
        }
    }
    return 2 * c + base;
}

#define A080393_CAP 4096
static bool A080393_have[A080393_CAP];
static uint64_t A080393_val[A080393_CAP];
static uint64_t A080393_next = 0;

seq_t a(idx_t n)
{
    if (n < A080393_CAP) {
        while (!A080393_have[n]) {
            uint64_t c = A080393_count(A080393_next);
            if (c < A080393_CAP && !A080393_have[c]) {
                A080393_have[c] = true;
                A080393_val[c] = A080393_next;
            }
            ++A080393_next;
        }
        return (seq_t)A080393_val[n];
    }
    for (uint64_t m = 0;; ++m) {
        if (A080393_count(m) == (uint64_t)n) return (seq_t)m;
    }
}
