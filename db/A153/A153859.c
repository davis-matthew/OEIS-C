/*
 * A153859  Triangle read by rows, A007318 * (A007476 * 0 ^(n-k)).
 * https://oeis.org/A153859
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = binomial(n,k) * A007476(k), 0 <= k <= n;
 *            A007476(0)=A007476(1)=1, A007476(n) = Sum_{k=0..n-2}
 *            binomial(n-2,k)*A007476(k); a(m) = T(r,k), m = r*(r+1)/2 + k
 * Range:     u8 n <= 39, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   gcd, isqrt_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/gcd.h"
#include "../utils/isqrt_u64.h"
#include "../utils/mem.h"

static seq_t *T153859_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *T153859_memo = NULL;
static idx_t T153859_memo_len = 0;
static seq_t *T153859_row = NULL;
static idx_t T153859_row_len = 0;

static seq_t A007476_a(idx_t n) {
    if (n >= T153859_memo_len) {
        T153859_memo = T153859_grow_zero(T153859_memo, T153859_memo_len, n + 1);
        for (idx_t i = T153859_memo_len; i <= n; i++) {
            if (i < 2) {
                T153859_memo[i] = 1;
            } else {
                idx_t m = i - 2;
                T153859_row = T153859_grow_zero(T153859_row, T153859_row_len, m + 1);
                T153859_row_len = m + 1;
                if (m == 0) {
                    T153859_row[0] = T153859_memo[0];
                } else {
                    seq_t prev = T153859_row[0];
                    T153859_row[0] = T153859_memo[m];
                    for (idx_t j = 1; j <= m; j++) {
                        seq_t tmp = 0;
                        if (j < m) tmp = T153859_row[j];
                        T153859_row[j] = T153859_row[j - 1] + prev;
                        prev = tmp;
                    }
                }
                T153859_memo[i] = T153859_row[m];
            }
        }
        T153859_memo_len = n + 1;
    }
    return T153859_memo[n];
}

static seq_t T153859_binom(idx_t r, idx_t k) {
    if (k > r - k)
        k = r - k;
    seq_t result = 1;
    for (idx_t i = 0; i < k; i++) {
        seq_t den = (seq_t)(i + 1);
        if (den == 0)
            break;
        seq_t g = gcd(result, den);
        seq_t d = den / g;
        result = (result / g) * ((seq_t)(r - i) / d);
    }
    return result;
}

seq_t a(idx_t n) {
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    while (r > 0 && r * (r + 1) / 2 > n)
        r--;
    idx_t k = n - r * (r + 1) / 2;
    return T153859_binom(r, k) * A007476_a(k);
}
