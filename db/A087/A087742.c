/*
 * A087742  a(n) = 1 + abs(prime(A005185(n)) - A005185(prime(n))).
 * https://oeis.org/A087742
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = 1 + abs(prime(A005185(n)) - A005185(prime(n))); A005185:
 *            a(1)=a(2)=1, a(n)=a(n-a(n-1))+a(n-a(n-2))
 * Range:     u8 n <= 76, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/nth_prime.h"

static seq_t *A005185_memo = NULL;
static idx_t A005185_len = 0;

static seq_t A005185_a(idx_t n) {
    if (n <= 0) return 0;
    if (n <= 2) return 1;
    if (n >= A005185_len) {
        idx_t new_len = n + 1;
        seq_t *p = mem_new(seq_t, (size_t)new_len);
        idx_t start = 3;
        if (A005185_memo != NULL) {
            mem_copy(p, A005185_memo, (size_t)A005185_len * sizeof(seq_t));
            mem_free(A005185_memo);
            start = A005185_len;
        } else {
            p[1] = 1;
            p[2] = 1;
        }
        A005185_memo = p;
        for (idx_t i = start; i <= n; i++) {
            idx_t i1 = i - (idx_t)(unsigned long long)A005185_memo[i - 1];
            idx_t i2 = i - (idx_t)(unsigned long long)A005185_memo[i - 2];
            A005185_memo[i] = A005185_memo[i1] + A005185_memo[i2];
        }
        A005185_len = new_len;
    }
    return A005185_memo[n];
}

seq_t a(idx_t n) {
    seq_t q = A005185_a(n);
    seq_t x = (seq_t)nth_prime((idx_t)(unsigned long long)q);
    idx_t pn = (idx_t)nth_prime(n);
    seq_t y = A005185_a(pn);
    seq_t d = (x >= y) ? (x - y) : (y - x);
    return d + 1;
}
