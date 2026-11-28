/*
 * A145736  Indices of palindromes in A033650.
 * https://oeis.org/A145736
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = index k+1 of the n-th palindrome in A033650, where
 *            A033650(0) = 7, A033650(k) = A033650(k-1) +
 *            reverse(A033650(k-1)); found by lazy forward search with decimal
 *            digit arrays
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

static unsigned char *A145736_buf[2] = {NULL, NULL};
static size_t A145736_cap = 0;
static size_t A145736_len = 0;
static int A145736_cur = 0;
static uint64_t A145736_k = 0;
static uint64_t *A145736_found = NULL;
static size_t A145736_nfound = 0;
static size_t A145736_fcap = 0;

seq_t a(idx_t n)
{
    if (!A145736_buf[0]) {
        A145736_cap = 1024;
        A145736_buf[0] = (unsigned char *)malloc(A145736_cap);
        A145736_buf[1] = (unsigned char *)malloc(A145736_cap);
        A145736_buf[0][0] = 7;
        A145736_len = 1;
        A145736_cur = 0;
        A145736_k = 0;
        A145736_fcap = 64;
        A145736_found = (uint64_t *)malloc(A145736_fcap * sizeof(uint64_t));
    }
    while (A145736_nfound < (size_t)n) {
        unsigned char *d = A145736_buf[A145736_cur];
        size_t len = A145736_len;
        /* palindrome check */
        bool pal = true;
        for (size_t i = 0; i < len / 2; ++i) {
            if (d[i] != d[len - 1 - i]) { pal = false; break; }
        }
        if (pal) {
            if (A145736_nfound == A145736_fcap) {
                A145736_fcap *= 2;
                A145736_found = (uint64_t *)realloc(A145736_found, A145736_fcap * sizeof(uint64_t));
            }
            A145736_found[A145736_nfound++] = A145736_k + 1;
            if (A145736_nfound >= (size_t)n) {
                /* still advance state so the next call resumes correctly */
            }
        }
        /* step: next = d + reverse(d) */
        if (len + 2 > A145736_cap) {
            size_t nc = A145736_cap * 2;
            A145736_buf[0] = (unsigned char *)realloc(A145736_buf[0], nc);
            A145736_buf[1] = (unsigned char *)realloc(A145736_buf[1], nc);
            A145736_cap = nc;
            d = A145736_buf[A145736_cur];
        }
        unsigned char *e = A145736_buf[1 - A145736_cur];
        unsigned carry = 0;
        for (size_t i = 0; i < len; ++i) {
            unsigned s = (unsigned)d[i] + (unsigned)d[len - 1 - i] + carry;
            if (s >= 10) { e[i] = (unsigned char)(s - 10); carry = 1; }
            else { e[i] = (unsigned char)s; carry = 0; }
        }
        if (carry) { e[len] = 1; len++; }
        A145736_len = len;
        A145736_cur = 1 - A145736_cur;
        A145736_k++;
    }
    return (seq_t)A145736_found[(size_t)n - 1];
}
