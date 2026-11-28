/*
 * A328113  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A327963(i) = A327963(j) for all i, j.
 * https://oeis.org/A328113
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A327963(n): the
 *            rank of first occurrence of A327963(n) among distinct values, in
 *            order of appearance (computed by scan with sorted table)
 * Range:     u8 n <= 43, u16 n <= 913, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool A328113_isprime_small(unsigned p)
{
    if (p < 2) return false;
    for (unsigned d = 2; d * d <= p; ++d)
        if (p % d == 0) return false;
    return true;
}

static seq_t A328113_deriv(seq_t n)
{
    if (n <= 1) return 0;
    seq_t result = 0;
    seq_t rem = n;
    for (seq_t p = 2; p * p <= rem; p++) {
        int e = 0;
        while (rem % p == 0) {
            e++;
            rem /= p;
        }
        if (e > 0) result += (n / p) * (seq_t)e;
    }
    if (rem > 1) result += n / rem;
    return result;
}

static bool A328113_has_pp(seq_t d)
{
    if (d <= 1) return false;
    for (unsigned p = 2; p <= 130; ++p) {
        if (!A328113_isprime_small(p)) continue;
        seq_t temp = d;
        unsigned e = 0;
        while (e < p && temp % (seq_t)p == 0) {
            temp /= (seq_t)p;
            ++e;
        }
        if (e >= p) return true;
    }
    return false;
}

static seq_t A328113_A276086(seq_t n)
{
    seq_t result = 1;
    unsigned p = 2;
    while (n > 0) {
        seq_t digit = n % (seq_t)p;
        n /= (seq_t)p;
        for (seq_t i = 0; i < digit; ++i)
            result *= (seq_t)p;
        do { ++p; } while (!A328113_isprime_small(p));
    }
    return result;
}

static seq_t A328113_base(seq_t nn)
{
    seq_t d = A328113_deriv(nn);
    if (A328113_has_pp(d))
        return A328113_A276086(nn);
    return d;
}

static seq_t *g_vals = NULL;      /* sorted distinct values */
static unsigned *g_vid = NULL;    /* their ids */
static unsigned *g_res = NULL;    /* a(k) for k <= g_done */
static size_t g_cap = 0;
static size_t g_cnt = 0;
static size_t g_done = 0;

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N > g_done) {
        if (N + 1 > g_cap) {
            size_t nc = g_cap * 2;
            if (nc < N + 16) nc = N + 16;
            if (g_vals == NULL) {
                g_vals = mem_new(seq_t, nc);
            } else {
                g_vals = mem_resize(seq_t, g_vals, nc);
            }
            g_vid = (unsigned *)realloc(g_vid, nc * sizeof(unsigned));
            g_res = (unsigned *)realloc(g_res, nc * sizeof(unsigned));
            g_cap = nc;
        }
        for (size_t k = g_done + 1; k <= N; ++k) {
            seq_t v = A328113_base((seq_t)k);
            size_t lo = 0, hi = g_cnt;
            while (lo < hi) {
                size_t mid = (lo + hi) / 2;
                if (g_vals[mid] < v) lo = mid + 1;
                else hi = mid;
            }
            unsigned id;
            if (lo < g_cnt && g_vals[lo] == v) {
                id = g_vid[lo];
            } else {
                for (size_t j = g_cnt; j > lo; --j) {
                    g_vals[j] = g_vals[j - 1];
                    g_vid[j] = g_vid[j - 1];
                }
                g_vals[lo] = v;
                id = (unsigned)(g_cnt + 1);
                g_vid[lo] = id;
                g_cnt++;
            }
            g_res[k] = id;
        }
        g_done = N;
    }
    return (seq_t)g_res[N];
}
