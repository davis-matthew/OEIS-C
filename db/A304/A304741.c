/*
 * A304741  Inverse permutation to A280866.
 * https://oeis.org/A304741
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A280866(k) = n (inverse permutation);
 *            computed by running the greedy generation of A280866 until n
 *            appears
 * Range:     u8 n <= 172, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *A304741_pos = NULL;   /* pos[m] = index of m in A280866, 0 if not yet */
static uint8_t  *A304741_run = NULL;   /* run length per prime */
static size_t A304741_cap = 0;
static size_t A304741_len = 0;         /* terms generated */
static size_t A304741_lo = 2;          /* smallest possibly unused */
static unsigned long long A304741_last = 0;

static void A304741_ensure(size_t m)
{
    if (m < A304741_cap) return;
    size_t nc = A304741_cap ? A304741_cap * 2 : 1024;
    while (nc <= m) nc *= 2;
    uint32_t *p = (uint32_t *)calloc(nc, sizeof(uint32_t));
    uint8_t *r = (uint8_t *)calloc(nc, sizeof(uint8_t));
    if (A304741_cap) {
        memcpy(p, A304741_pos, A304741_cap * sizeof(uint32_t));
        memcpy(r, A304741_run, A304741_cap * sizeof(uint8_t));
    }
    free(A304741_pos);
    free(A304741_run);
    A304741_pos = p;
    A304741_run = r;
    A304741_cap = nc;
}

static size_t A304741_factor(unsigned long long n, unsigned long long *pf)
{
    size_t c = 0;
    if (n <= 1) return 0;
    if ((n & 1) == 0) {
        pf[c++] = 2;
        while ((n & 1) == 0) n >>= 1;
    }
    for (unsigned long long f = 3; f * f <= n; f += 2) {
        if (n % f == 0) {
            pf[c++] = f;
            while (n % f == 0) n /= f;
        }
    }
    if (n > 1) pf[c++] = n;
    return c;
}

static void A304741_step(void)
{
    if (A304741_len == 0) {
        A304741_ensure(16);
        A304741_pos[1] = 1;
        A304741_len = 1;
        A304741_last = 1;
        return;
    }
    unsigned long long lpf[64], cpf[64];
    size_t lc = A304741_factor(A304741_last, lpf);
    for (size_t i = 0; i < lc; i++) A304741_ensure((size_t)lpf[i]);

    A304741_ensure(A304741_lo);
    while (A304741_pos[A304741_lo]) {
        A304741_lo++;
        A304741_ensure(A304741_lo);
    }
    unsigned long long cand = A304741_lo;
    for (;; cand++) {
        A304741_ensure((size_t)cand);
        if (A304741_pos[cand]) continue;
        bool ok = true;
        for (size_t i = 0; i < lc; i++) {
            unsigned long long p = lpf[i];
            if (cand % p != 0 && A304741_run[p] == 1) { ok = false; break; }
        }
        if (ok) break;
    }
    size_t cc = A304741_factor(cand, cpf);
    for (size_t i = 0; i < cc; i++) A304741_ensure((size_t)cpf[i]);
    for (size_t i = 0; i < lc; i++) {
        unsigned long long p = lpf[i];
        if (cand % p == 0) A304741_run[p]++;
        else A304741_run[p] = 0;
    }
    for (size_t i = 0; i < cc; i++) {
        unsigned long long p = cpf[i];
        if (A304741_last % p != 0) A304741_run[p] = 1;
    }
    A304741_len++;
    A304741_pos[cand] = (uint32_t)A304741_len;
    A304741_last = cand;
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    if (A304741_len == 0) A304741_step();
    A304741_ensure(m);
    while (A304741_pos[m] == 0) {
        A304741_step();
        A304741_ensure(m);
    }
    return (seq_t)A304741_pos[m];
}
