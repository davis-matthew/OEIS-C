/*
 * A121717  Numbers m such that A121711(m) <= m.
 * https://oeis.org/A121717
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m (m>=1) with A121711(m) <= m; found by direct
 *            search, generating A121711 by greedy lexicographic construction
 * Range:     u8 n <= 10, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A121711_vals = NULL;
static size_t A121711_cap = 0;
static idx_t A121711_computed = 0;
static seq_t A121711_sum = 0;
static bool *A121711_used = NULL;
static size_t A121711_used_cap = 0;
static size_t A121711_lo = 1;

static void A121711_use_grow(size_t need)
{
    if (need < A121711_used_cap) return;
    size_t nc = A121711_used_cap ? A121711_used_cap : 128;
    while (nc <= need) nc <<= 1;
    A121711_used = (bool *)realloc(A121711_used, nc * sizeof(bool));
    memset(A121711_used + A121711_used_cap, 0, (nc - A121711_used_cap) * sizeof(bool));
    A121711_used_cap = nc;
}

static seq_t A121711_a(idx_t n)
{
    if (A121711_vals == NULL) {
        A121711_cap = 64;
        A121711_vals = mem_new(seq_t, A121711_cap);
        A121711_use_grow(127);
    }
    if ((size_t)n > A121711_cap) {
        while (A121711_cap < (size_t)n) A121711_cap <<= 1;
        A121711_vals = mem_resize(seq_t, A121711_vals, A121711_cap);
    }
    while (A121711_computed < n) {
        idx_t k = A121711_computed + 1;
        if (k == 1) {
            A121711_vals[0] = (seq_t)1;
            A121711_use_grow(1);
            A121711_used[1] = true;
            A121711_sum = (seq_t)1;
        } else {
            size_t cand = A121711_lo;
            for (;;) {
                A121711_use_grow(cand + 1);
                if (!A121711_used[cand]) {
                    seq_t c = (seq_t)cand;
                    seq_t g1 = gcd(A121711_sum + (seq_t)1, c);
                    seq_t g2 = gcd(A121711_sum, c + (seq_t)1);
                    if (g1 > g2) {
                        A121711_vals[k - 1] = c;
                        A121711_used[cand] = true;
                        A121711_sum += c;
                        break;
                    }
                }
                ++cand;
            }
        }
        while (A121711_lo < A121711_used_cap && A121711_used[A121711_lo]) ++A121711_lo;
        A121711_computed = k;
    }
    return A121711_vals[n - 1];
}

seq_t a(idx_t n)
{
    static idx_t *res = NULL;
    static size_t cnt = 0, cap = 0;
    static idx_t checked = 0;

    while (cnt < (size_t)n) {
        idx_t m = ++checked;
        seq_t v = A121711_a(m);
        if (v <= (seq_t)m) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                res = (idx_t *)realloc(res, cap * sizeof(idx_t));
            }
            res[cnt++] = m;
        }
    }
    return (seq_t)res[n - 1];
}
