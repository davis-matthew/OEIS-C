/*
 * A270997  Numbers k such that k | A006190(k-1).
 * https://oeis.org/A270997
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A006190(k-1) == 0 (mod k), where
 *            A006190(m)=3*A006190(m-1)+A006190(m-2), A006190(0)=0,
 *            A006190(1)=1; computed by search with fast doubling mod k
 * Range:     u8 n <= 27, u16 n <= 3294, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef unsigned __int128 A270997_u128;

static int A270997_test(uint64_t k) {
    uint64_t m = k - 1;
    uint64_t a = 0, b = 1 % k; /* P(0), P(1) mod k */
    int top = 63;
    if (m == 0) return 1;
    while (!((m >> top) & 1)) top--;
    for (int i = top; i >= 0; i--) {
        /* doubling */
        A270997_u128 t = (A270997_u128)2 * b + (A270997_u128)3 * (k - a);
        uint64_t u = (uint64_t)(t % k);
        uint64_t c = (uint64_t)(((A270997_u128)a * u) % k);
        uint64_t d = (uint64_t)((((A270997_u128)a * a) + ((A270997_u128)b * b)) % k);
        if ((m >> i) & 1) {
            a = d;
            b = (uint64_t)(((A270997_u128)3 * d + c) % k);
        } else {
            a = c;
            b = d;
        }
    }
    return a % k == 0;
}

static uint64_t *A270997_terms = 0;
static uint64_t A270997_cnt = 0, A270997_cap = 0, A270997_last = 0;

seq_t a(idx_t n) {
    while (A270997_cnt < (uint64_t)n) {
        uint64_t k = ++A270997_last;
        if (A270997_test(k)) {
            if (A270997_cnt == A270997_cap) {
                A270997_cap = A270997_cap ? A270997_cap * 2 : 1024;
                A270997_terms = (uint64_t *)realloc(A270997_terms, A270997_cap * sizeof(uint64_t));
            }
            A270997_terms[A270997_cnt++] = k;
        }
    }
    return (seq_t)A270997_terms[n - 1];
}
