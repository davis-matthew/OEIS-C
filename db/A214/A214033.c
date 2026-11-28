/*
 * A214033  Places n where A214030(n) = n or A214030(n) = n-2.
 * https://oeis.org/A214033
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th m >= 1 with A214030(m) = m or A214030(m) = m-2,
 *            where A214030(m) = z(m)-1, z(m) = min{k>=1 : m | U(k)}, U(1)=1,
 *            U(2)=2, U(k)=c_k*U(k-1)+U(k-2), c_k = 3 for odd k, 2 for even k
 *            (k>=3); found by search
 * Range:     u8 n <= 19, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A214033_terms = NULL;
static size_t A214033_cnt = 0, A214033_cap = 0;
static uint64_t A214033_next = 1;

static bool A214033_ok(uint64_t m)
{
    uint64_t r_prev, r_cur, k;
    if (m <= 2) return false;
    r_prev = 1 % m;
    r_cur = 2 % m;
    /* z(m) must equal m+1 or m-1 */
    if (r_cur == 0) return false;
    for (k = 3; k <= m + 1; k++) {
        uint64_t coeff = ((k - 2) & 1) ? 3 : 2;
        uint64_t r_next = (coeff * r_cur + r_prev) % m;
        if (r_next == 0)
            return (k - 1 == m) || (k - 1 == m - 2) ? ((k == m + 1) || (k == m - 1)) : false;
        r_prev = r_cur;
        r_cur = r_next;
    }
    return false;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A214033_cnt < (size_t)n) {
        if (A214033_ok(A214033_next)) {
            if (A214033_cnt == A214033_cap) {
                A214033_cap = A214033_cap ? A214033_cap * 2 : 1024;
                A214033_terms = (uint64_t *)realloc(A214033_terms, A214033_cap * sizeof(uint64_t));
            }
            A214033_terms[A214033_cnt++] = A214033_next;
        }
        A214033_next++;
    }
    return (seq_t)A214033_terms[n - 1];
}
