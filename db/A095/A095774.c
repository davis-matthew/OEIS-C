/*
 * A095774  a(n)=2*A003160(n)-n.
 * https://oeis.org/A095774
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 2*A003160(n) - n, where A003160(n) = n -
 *            A003160(A003160(n-1)) - A003160(A003160(n-2)), A003160(1) =
 *            A003160(2) = 1
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A003160_memo = 0;
static idx_t A003160_cnt = 0;
static idx_t A003160_cap = 0;

static uint64_t A003160_get(idx_t n) {
    if (n < 1) return 0;
    if (n < 3) return 1;
    if (n >= A003160_cap) {
        idx_t newcap = A003160_cap ? A003160_cap * 2 : 1024;
        if (newcap <= n) newcap = n + 1;
        uint64_t *p = (uint64_t *)realloc(A003160_memo, (size_t)newcap * sizeof(uint64_t));
        if (!p) return 0;
        A003160_memo = p;
        A003160_cap = newcap;
    }
    if (A003160_cnt < 3) {
        A003160_memo[0] = 0;
        A003160_memo[1] = 1;
        A003160_memo[2] = 1;
        A003160_cnt = 3;
    }
    while (A003160_cnt <= n) {
        idx_t i = A003160_cnt;
        A003160_memo[i] = (uint64_t)i - A003160_memo[A003160_memo[i - 1]] - A003160_memo[A003160_memo[i - 2]];
        A003160_cnt++;
    }
    return A003160_memo[n];
}

seq_t a(idx_t n) {
    return (seq_t)2 * (seq_t)A003160_get(n) - (seq_t)n;
}
