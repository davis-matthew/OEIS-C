/*
 * A340656  Numbers without a twice-balanced factorization.
 * https://oeis.org/A340656
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) is the n-th k >= 1 having no factorization into
 *            exactly omega(k) factors > 1 whose maximum bigomega equals
 *            omega(k) (found by a depth-first search over factorizations in
 *            nonincreasing order)
 * Range:     u8 n <= 145, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A340656_bo(uint64_t m) {
    int c = 0;
    while (m % 2 == 0) { c++; m /= 2; }
    for (uint64_t i = 3; i * i <= m; i += 2)
        while (m % i == 0) { c++; m /= i; }
    if (m > 1) c++;
    return c;
}

static int A340656_om(uint64_t m) {
    int c = 0;
    if (m % 2 == 0) { c++; while (m % 2 == 0) m /= 2; }
    for (uint64_t i = 3; i * i <= m; i += 2)
        if (m % i == 0) { c++; while (m % i == 0) m /= i; }
    if (m > 1) c++;
    return c;
}

/* Can m be split into exactly k factors, each <= maxd, each with bigomega <= w,
   such that (hasmax or some factor has bigomega == w)? */
static bool A340656_rec(uint64_t m, uint64_t maxd, int k, bool hasmax, int w) {
    if (m == 1) return k == 0 && hasmax;
    if (k == 0) return false;
    int om = A340656_bo(m);
    if (om < k) return false;
    if (om > k * w) return false;
    if (k == 1) {
        if (m > maxd) return false;
        if (om > w) return false;
        return hasmax || om == w;
    }
    uint64_t top = m < maxd ? m : maxd;
    for (uint64_t d = top; d >= 2; d--) {
        if (m % d) continue;
        int od = A340656_bo(d);
        if (od > w) continue;
        if (A340656_rec(m / d, d, k - 1, hasmax || od == w, w)) return true;
    }
    return false;
}

static bool A340656_balanced(uint64_t n) {
    if (n == 1) return true;
    int w = A340656_om(n);
    return A340656_rec(n, n, w, false, w);
}

seq_t a(idx_t n) {
    static idx_t *terms = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t next = 2;
    while (cnt < (size_t)n) {
        uint64_t x = next++;
        if (!A340656_balanced(x)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (idx_t *)realloc(terms, cap * sizeof(idx_t));
            }
            terms[cnt++] = (idx_t)x;
        }
    }
    return (seq_t)terms[n - 1];
}
