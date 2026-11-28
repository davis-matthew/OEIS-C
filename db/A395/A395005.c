/*
 * A395005  Numbers k such that k can be expressed as A003418(i)/j where j <=
 *          i.
 * https://oeis.org/A395005
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: for each row i, collect every A003418(i)/j (1 <= j <=
 *            i), using a factored form when A003418(i) itself overflows;
 *            merge into a sorted, de-duplicated list. A term is final once it
 *            is below 2^(i+1-bitlen(i+1)) <= A003418(i')/i' for all i' > i
 * Range:     u8 n <= 19, u16 n <= 51, u32 n <= 144, u64 n <= 388,
 *            u128 n <= 1198, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static bool a395005_isprime(idx_t p) {
    if (p < 2) return false;
    for (idx_t d = 2; d * d <= p; d++) if (p % d == 0) return false;
    return true;
}

/* lcm(1..i)/j computed from prime factorization; false if it overflows seq_t */
static bool a395005_rowval(idx_t i, idx_t j, seq_t *out) {
    seq_t r = 1;
    for (idx_t p = 2; p <= i; p++) {
        if (!a395005_isprime(p)) continue;
        int e = 0;
        idx_t pw = p;
        while (pw <= i) { e++; if (pw > i / p) break; pw *= p; }
        int v = 0;
        idx_t jj = j;
        while (jj % p == 0) { v++; jj /= p; }
        for (int k = 0; k < e - v; k++) {
            seq_t r2 = r * (seq_t)p;
            if (r2 / (seq_t)p != r) return false;
            r = r2;
        }
    }
    *out = r;
    return true;
}

seq_t a(idx_t n) {
    static seq_t *vals = NULL;
    static size_t cnt = 0;
    static idx_t I = 0;
    static seq_t L = 1;
    static bool Lover = false;
    static bool done = false;

    if (n == 0) return (seq_t)0;

    for (;;) {
        seq_t q = 1;
        bool have_bound = false;
        if (!done && I >= 7) {
            idx_t i1 = I + 1, b = 0, x = i1;
            while (x) { b++; x >>= 1; }
            idx_t s = i1 - b;
            bool over = false;
            for (idx_t k = 0; k < s; k++) {
                seq_t q2 = q * 2;
                if (q2 / 2 != q) { over = true; break; }
                q = q2;
            }
            if (over) done = true;
            else have_bound = true;
        }
        if ((idx_t)cnt >= n) {
            seq_t t = vals[n - 1];
            if (done) return t;
            if (have_bound && t < q) return t;
        }
        if (done) return (seq_t)0;

        idx_t i = I + 1;
        if (!Lover) {
            seq_t g = gcd(L, (seq_t)i);
            seq_t l1 = L / g;
            seq_t m = l1 * (seq_t)i;
            if (m / (seq_t)i != l1) Lover = true;
            else L = m;
        }
        I = i;

        seq_t *row = mem_new(seq_t, (size_t)i);
        size_t rc = 0;
        for (idx_t j = i; j >= 1; j--) {
            seq_t v;
            if (!Lover) { v = L / (seq_t)j; row[rc++] = v; }
            else if (a395005_rowval(i, j, &v)) row[rc++] = v;
        }
        /* row is ascending (strictly, since j decreasing) */
        seq_t *nv = mem_new(seq_t, cnt + rc + 1);
        size_t x = 0, y = 0, w = 0;
        while (x < cnt || y < rc) {
            seq_t v;
            if (y >= rc || (x < cnt && vals[x] <= row[y])) v = vals[x++];
            else v = row[y++];
            if (w == 0 || nv[w - 1] != v) nv[w++] = v;
        }
        mem_free(row);
        if (vals) mem_free(vals);
        vals = nv;
        cnt = w;
    }
}
