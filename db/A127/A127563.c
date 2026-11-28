/*
 * A127563  a(n) = sum{k=1 to n} A127562(k).
 * https://oeis.org/A127563
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A127562(k), where A127562 is computed
 *            greedily: A127562(1)=1, A127562(2)=2, and for k>=3 A127562(k) is
 *            the smallest positive integer not used yet such that the running
 *            sum divides the running product. The running product is stored
 *            as a table of prime exponents
 * Range:     u8 n <= 17, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *g_sums = NULL;   /* g_sums[i] = a(i+1) */
static size_t g_cnt = 0, g_scap = 0;
static uint32_t *g_ex = NULL;     /* g_ex[p] = exponent of prime p in running product */
static size_t g_excap = 0;
static bool *g_used = NULL;
static size_t g_ucap = 0;

static void ensure_ex(size_t need)
{
    if (need <= g_excap) return;
    size_t nc = g_excap ? g_excap : 64;
    while (nc < need) nc *= 2;
    g_ex = (uint32_t *)realloc(g_ex, nc * sizeof(uint32_t));
    memset(g_ex + g_excap, 0, (nc - g_excap) * sizeof(uint32_t));
    g_excap = nc;
}

static void ensure_used(size_t need)
{
    if (need <= g_ucap) return;
    size_t nc = g_ucap ? g_ucap : 64;
    while (nc < need) nc *= 2;
    g_used = (bool *)realloc(g_used, nc * sizeof(bool));
    memset(g_used + g_ucap, 0, (nc - g_ucap) * sizeof(bool));
    g_ucap = nc;
}

static bool is_used(uint64_t m)
{
    return m < g_ucap && g_used[m];
}

/* add (sign=+1) or remove (sign=-1) the prime factors of m in the exponent table */
static void apply_factors(uint64_t m, int sign)
{
    ensure_ex((size_t)m + 1);
    uint64_t p;
    for (p = 2; p * p <= m; p++) {
        while (m % p == 0) {
            m /= p;
            if (sign > 0) g_ex[p]++; else g_ex[p]--;
        }
    }
    if (m > 1) {
        if (sign > 0) g_ex[m]++; else g_ex[m]--;
    }
}

/* does t divide the product described by the exponent table? */
static bool divides_product(uint64_t t)
{
    uint64_t p;
    for (p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            uint32_t e = 0;
            while (t % p == 0) { t /= p; e++; }
            if (p >= g_excap || g_ex[p] < e) return false;
        }
    }
    if (t > 1) {
        if (t >= g_excap || g_ex[t] < 1) return false;
    }
    return true;
}

static void push_term(uint64_t m)
{
    if (g_cnt == g_scap) {
        size_t nc = g_scap ? g_scap * 2 : 64;
        g_sums = (uint64_t *)realloc(g_sums, nc * sizeof(uint64_t));
        g_scap = nc;
    }
    uint64_t prev = g_cnt ? g_sums[g_cnt - 1] : 0;
    g_sums[g_cnt++] = prev + m;
    ensure_used((size_t)m + 1);
    g_used[m] = true;
}

static void extend_one(void)
{
    if (g_cnt == 0) { ensure_ex(64); push_term(1); return; }
    if (g_cnt == 1) { apply_factors(2, 1); push_term(2); return; }
    uint64_t S = g_sums[g_cnt - 1];
    uint64_t m;
    for (m = 1;; m++) {
        if (is_used(m)) continue;
        apply_factors(m, 1);
        if (divides_product(S + m)) {
            push_term(m);
            return;
        }
        apply_factors(m, -1);
    }
}

seq_t a(idx_t n)
{
    while (g_cnt < (size_t)n) extend_one();
    return (seq_t)g_sums[n - 1];
}
