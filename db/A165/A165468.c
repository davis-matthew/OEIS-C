/*
 * A165468  a(n) = (A165469(n)-3)/4.
 * https://oeis.org/A165468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A165469(n)-3)/4, where A165469 lists the m = 4k+3 whose
 *            partial sums Sum_{i=1..u} J(i,m), 1 <= u <= (m-1)/2, are never
 *            zero; computed by search
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* SHARED_HELPER: Jacobi symbol (a|n) for odd positive n */
static int A165468_jacobi(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return (n == 1) ? 1 : 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t r = n & 7;
            if (r == 3 || r == 5) res = -res;
        }
        uint64_t t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

static uint64_t *A165468_terms = NULL;   /* stores k with m = 4k+3 */
static size_t A165468_cnt = 0, A165468_cap = 0;
static uint64_t A165468_next = 3;

seq_t a(idx_t n)
{
    if (A165468_terms == NULL) {
        A165468_cap = 64;
        A165468_terms = (uint64_t *)malloc(A165468_cap * sizeof(uint64_t));
    }
    while (A165468_cnt < (size_t)n) {
        uint64_t m = A165468_next;
        int sum = 0;
        int ok = 1;
        uint64_t limit = (m - 1) / 2;
        for (uint64_t u = 1; u <= limit; ++u) {
            sum += A165468_jacobi(u, m);
            if (sum == 0) { ok = 0; break; }
        }
        if (ok) {
            if (A165468_cnt == A165468_cap) {
                A165468_cap <<= 1;
                A165468_terms = (uint64_t *)realloc(A165468_terms, A165468_cap * sizeof(uint64_t));
            }
            A165468_terms[A165468_cnt++] = (m - 3) / 4;
        }
        A165468_next += 4;
    }
    return (seq_t)A165468_terms[n - 1];
}
