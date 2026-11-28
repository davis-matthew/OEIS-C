/*
 * A116062  Brilliant numbers (A078972) made of nontrivial runs of identical
 *          digits.
 * https://oeis.org/A116062
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th Brilliant number (A078972) all of whose maximal runs
 *            of identical decimal digits have length >= 2; computed by
 *            ordered digit-string generation plus factor test
 * Range:     u8 none, u16 n <= 2, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *rb_cache = NULL;
static size_t rb_size = 0, rb_cap = 0;
static int rb_len = 1;

static bool rb_prime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

static bool rb_brilliant(uint64_t n, int d)
{
    int k = (d + 1) / 2;
    uint64_t lo = 1, hi;
    for (int i = 1; i < k; i++) lo *= 10;
    hi = lo * 10 - 1;
    uint64_t p = (n + hi - 1) / hi;
    if (p < lo) p = lo;
    if (p < 2) p = 2;
    for (; p * p <= n; p++) {
        if (n % p == 0) {
            uint64_t q = n / p;
            if (q > hi) continue;
            return rb_prime(p) && rb_prime(q);
        }
    }
    return false;
}

static void rb_push(uint64_t v)
{
    if (rb_size == rb_cap) {
        rb_cap = rb_cap ? rb_cap * 2 : 64;
        rb_cache = (uint64_t *)realloc(rb_cache, rb_cap * sizeof(uint64_t));
        if (!rb_cache) abort();
    }
    rb_cache[rb_size++] = v;
}

static void rb_dfs(int pos, int total, int prev, int run, uint64_t val)
{
    if (pos == total) {
        if (run >= 2 && rb_brilliant(val, total)) rb_push(val);
        return;
    }
    int rem = total - pos;
    for (int dg = (pos == 0 ? 1 : 0); dg <= 9; dg++) {
        int nrun;
        if (pos > 0 && dg == prev) nrun = run + 1;
        else {
            if (pos > 0 && run < 2) continue;
            if (rem < 2) continue;
            nrun = 1;
        }
        rb_dfs(pos + 1, total, dg, nrun, val * 10 + (uint64_t)dg);
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (rb_size < (size_t)n && rb_len < 19) {
        rb_len++;
        rb_dfs(0, rb_len, -1, 0, 0);
    }
    if (rb_size < (size_t)n) return (seq_t)0;
    return (seq_t)rb_cache[n - 1];
}
