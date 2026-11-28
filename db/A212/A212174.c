/*
 * A212174  Row n of table represents second signature of A013929(n): list of
 *          exponents >= 2 in canonical prime factorization of A013929(n), in
 *          nonincreasing order.
 * https://oeis.org/A212174
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = n-th term of the concatenated rows; row k lists the
 *            exponents >= 2 in the factorization of the k-th non-squarefree
 *            number A013929(k), in nonincreasing order (computed by
 *            sieve-like trial-division scan)
 * Range:     u8 n <= 4492, u16 n <= 4492, u32 n <= 4492, u64 n <= 4492,
 *            u128 n <= 4492, big any n
 * Validated: full, pass, 4492 terms through n = 4492 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned char *A212174_buf = NULL;
static size_t A212174_len = 0, A212174_cap = 0;
static uint64_t A212174_next = 4;

static void A212174_push(unsigned char v)
{
    if (A212174_len == A212174_cap) {
        A212174_cap = A212174_cap ? A212174_cap * 2 : 1024;
        A212174_buf = (unsigned char *)realloc(A212174_buf, A212174_cap);
    }
    A212174_buf[A212174_len++] = v;
}

static void A212174_process(uint64_t m)
{
    unsigned char ex[64];
    int k = 0;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; ++e; }
            if (e >= 2) ex[k++] = (unsigned char)e;
        }
    }
    /* remaining m is 1 or a prime with exponent 1 */
    for (int i = 1; i < k; ++i) {
        unsigned char key = ex[i];
        int j = i - 1;
        while (j >= 0 && ex[j] < key) { ex[j + 1] = ex[j]; --j; }
        ex[j + 1] = key;
    }
    for (int i = 0; i < k; ++i) A212174_push(ex[i]);
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A212174_len < (size_t)n) {
        A212174_process(A212174_next);
        ++A212174_next;
    }
    return (seq_t)A212174_buf[(size_t)n - 1];
}
