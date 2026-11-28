/*
 * A235037  Number of terms of A014847 that are not greater than n.
 * https://oeis.org/A235037
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k <= n : k divides binomial(2k,k)} (A014847 terms <=
 *            n), computed by a search over k with p-adic valuations
 * Range:     u8 n <= 2000, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t A235037_legendre(idx_t n, idx_t p) {
    idx_t res = 0;
    while (n) {
        n /= p;
        res += n;
    }
    return res;
}

static bool A235037_good(idx_t k) {
    idx_t tmp = k;
    for (idx_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            idx_t e = 0;
            while (tmp % p == 0) { tmp /= p; ++e; }
            idx_t ex = A235037_legendre(2 * k, p) - 2 * A235037_legendre(k, p);
            if (ex < e) return false;
        }
    }
    if (tmp > 1) {
        idx_t ex = A235037_legendre(2 * k, tmp) - 2 * A235037_legendre(k, tmp);
        if (ex < 1) return false;
    }
    return true;
}

static idx_t *A235037_terms = NULL;
static size_t A235037_len = 0, A235037_cap = 0;
static idx_t A235037_next = 1;

seq_t a(idx_t n) {
    while (A235037_next <= n) {
        if (A235037_good(A235037_next)) {
            if (A235037_len == A235037_cap) {
                A235037_cap = A235037_cap ? A235037_cap * 2 : 64;
                A235037_terms = (idx_t *)realloc(A235037_terms, A235037_cap * sizeof(idx_t));
            }
            A235037_terms[A235037_len++] = A235037_next;
        }
        ++A235037_next;
    }
    size_t lo = 0, hi = A235037_len;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A235037_terms[mid] <= n) lo = mid + 1; else hi = mid;
    }
    return (seq_t)lo;
}
