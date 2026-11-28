/*
 * A156791  INVERTi transform of A006973.
 * https://oeis.org/A156791
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   b(m) = A006973(m+1); a(1) = b(1), a(n) = b(n) - Sum_{k=1..n-1}
 *            a(k)*b(n-k) (INVERTi transform of A006973 with offset 1)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 34,
 *            big any n
 * Validated: full, pass, 440 terms through n = 440 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A6973_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t A6973_u128_to_seq(unsigned __int128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

static bool A6973_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static seq_t *A6973_memo = NULL;
static bool *A6973_have = NULL;
static seq_t *A6973_fact = NULL;
static idx_t A6973_cap = 0;

static void A6973_ensure(idx_t n) {
    if (n < A6973_cap) return;
    idx_t newcap = n + 1;
    A6973_memo = A6973_grow_zero(A6973_memo, A6973_cap, newcap);
    A6973_fact = A6973_grow_zero(A6973_fact, A6973_cap, newcap);
    A6973_have = (bool *)realloc(A6973_have, newcap * sizeof(bool));
    for (idx_t i = A6973_cap; i < newcap; i++) {
        A6973_have[i] = false;
        if (i == 0) A6973_fact[0] = 1;
        else A6973_fact[i] = A6973_fact[i - 1] * (seq_t)i;
    }
    A6973_cap = newcap;
}

static seq_t A6973_spow(seq_t b, idx_t e) {
    seq_t r = 1;
    while (e) {
        if (e & 1) r = r * b;
        e >>= 1;
        if (e) b = b * b;
    }
    return r;
}

static seq_t A6973_small_binom(idx_t m, idx_t r) {
    unsigned __int128 v = 1;
    for (idx_t i = 0; i < r; i++)
        v = v * (unsigned __int128)(m - i) / (unsigned __int128)(i + 1);
    return A6973_u128_to_seq(v);
}

static seq_t A006973_a(idx_t n) {
    if (n <= 1) return 0;
    A6973_ensure(n);
    if (A6973_have[n]) return A6973_memo[n];
    bool fixed = A6973_is_fixed_width();
    seq_t pos = 0, neg = 0;
    for (idx_t k = 2; 2 * k <= n; k++) {
        if (n % k != 0) continue;
        idx_t d = n / k;
        seq_t ak = A006973_a(k);
        seq_t c;
        if (fixed) {
            c = A6973_small_binom(n - 1, k - 1);
            for (idx_t j = 1; j < d; j++) c = c * A6973_small_binom(j * k, k);
        } else {
            c = A6973_fact[n - 1] / (A6973_fact[k - 1] * A6973_spow(A6973_fact[k], d - 1));
        }
        seq_t t = c * A6973_spow(ak, d);
        if (d & 1) neg += t;
        else pos += t;
    }
    seq_t r = A6973_fact[n - 1] + pos - neg;
    A6973_memo[n] = r;
    A6973_have[n] = true;
    return r;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    seq_t *b = mem_new(seq_t, (size_t)(n + 1));
    seq_t *s = mem_new(seq_t, (size_t)(n + 1));
    for (idx_t m = 1; m <= n; m++) b[m] = A006973_a(m + 1);
    for (idx_t i = 1; i <= n; i++) {
        seq_t v = b[i];
        for (idx_t k = 1; k < i; k++) v = v - s[k] * b[i - k];
        s[i] = v;
    }
    seq_t res = s[n];
    mem_free(b);
    mem_free(s);
    return res;
}
