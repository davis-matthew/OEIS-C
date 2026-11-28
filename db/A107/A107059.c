/*
 * A107059  Records in A107058.
 * https://oeis.org/A107059
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) = n-th record value of A107058(k) = p_k*p_{k+1} -
 *            (largest prime < p_k*p_{k+1}), scanning k = 1, 2,
 * Range:     u8 n <= 16, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t A107059_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A107059_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A107059_mulmod(r, b, m);
        b = A107059_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A107059_isprime(uint64_t n)
{
    static const uint64_t sp[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    size_t i;
    if (n < 2) return false;
    for (i = 0; i < 12; ++i) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (i = 0; i < 12; ++i) {
        uint64_t x = A107059_powmod(sp[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        int r;
        for (r = 1; r < s; ++r) {
            x = A107059_mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static uint64_t A107059_nextprime(uint64_t p)
{
    uint64_t c = p + 1;
    while (!A107059_isprime(c)) ++c;
    return c;
}

static uint64_t A107059_gap(uint64_t prod)
{
    uint64_t c = prod - 1;
    while (!A107059_isprime(c)) --c;
    return prod - c;
}

static uint64_t *A107059_recs = NULL;
static size_t A107059_cnt = 0;
static size_t A107059_cap = 0;
static uint64_t A107059_p = 2, A107059_q = 3, A107059_mx = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t need = (size_t)n;
    while (A107059_cnt < need) {
        uint64_t m = A107059_gap(A107059_p * A107059_q);
        if (m > A107059_mx) {
            A107059_mx = m;
            if (A107059_cnt == A107059_cap) {
                A107059_cap = A107059_cap ? A107059_cap * 2 : 64;
                A107059_recs = (uint64_t *)realloc(A107059_recs, A107059_cap * sizeof(uint64_t));
            }
            A107059_recs[A107059_cnt++] = m;
        }
        A107059_p = A107059_q;
        A107059_q = A107059_nextprime(A107059_q);
    }
    return (seq_t)A107059_recs[need - 1];
}
