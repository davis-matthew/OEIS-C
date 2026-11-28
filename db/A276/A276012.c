/*
 * A276012  Permutation of nonnegative integers: a(n) =
 *          A273663(A225901(A256450(n))).
 * https://oeis.org/A276012
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A273663(A225901(A256450(n))); A256450 by search for
 *            numbers with a 1 in factorial base, A273663 by cumulative count
 *            of maximal factorial-base digits
 * Range:     u8 n <= 95, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool A256450_has_one(idx_t m)
{
    idx_t k = 1;
    while (m > 0) {
        if (m % (k + 1) == 1) return true;
        m /= (k + 1);
        k++;
    }
    return false;
}

static idx_t *A256450_c = NULL;
static idx_t A256450_len = 0, A256450_cap = 0, A256450_next = 2;

static idx_t A256450_a(idx_t n)
{
    if (!A256450_c) {
        A256450_cap = 64;
        A256450_c = (idx_t *)malloc(sizeof(idx_t) * (size_t)A256450_cap);
        A256450_c[0] = 1;
        A256450_len = 1;
    }
    while (A256450_len <= n) {
        while (!A256450_has_one(A256450_next)) A256450_next++;
        if (A256450_len >= A256450_cap) {
            A256450_cap *= 2;
            A256450_c = (idx_t *)realloc(A256450_c, sizeof(idx_t) * (size_t)A256450_cap);
        }
        A256450_c[A256450_len++] = A256450_next++;
    }
    return A256450_c[n];
}

static idx_t A225901_a(idx_t n)
{
    idx_t result = 0, fact = 1, k = 1;
    while (n > 0) {
        idx_t d = n % (k + 1);
        if (d != 0) result += (k + 1 - d) * fact;
        n /= (k + 1);
        fact *= (k + 1);
        k++;
    }
    return result;
}

static bool A273663_has_max_digit(idx_t n)
{
    idx_t k = 1;
    while (n > 0) {
        if (n % (k + 1) == k) return true;
        n /= (k + 1);
        k++;
    }
    return false;
}

static seq_t *A273663_cache = NULL;
static idx_t A273663_cnt = 0, A273663_cap = 0;

static seq_t A273663_a(idx_t n)
{
    if (n <= 1) return 0;
    if (!A273663_cache) {
        A273663_cap = 1024;
        A273663_cache = mem_new(seq_t, (size_t)A273663_cap);
        A273663_cnt = 2;
    }
    if (n >= A273663_cnt) {
        if (n >= A273663_cap) {
            idx_t nc = A273663_cap;
            while (nc <= n) nc *= 2;
            A273663_cache = mem_resize(seq_t, A273663_cache, (size_t)nc);
            A273663_cap = nc;
        }
        for (idx_t i = A273663_cnt; i <= n; i++) {
            seq_t v = A273663_cache[i - 1];
            if (A273663_has_max_digit(i)) v = v + 1;
            A273663_cache[i] = v;
        }
        A273663_cnt = n + 1;
    }
    return A273663_cache[n];
}

seq_t a(idx_t n)
{
    return A273663_a(A225901_a(A256450_a(n)));
}
