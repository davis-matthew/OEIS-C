/*
 * A274688  First differences of A274687.
 * https://oeis.org/A274688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (-1)^n * A053661(n+1); A053661 computed by greedy sieve:
 *            A053661(1)=1, then smallest unused positive integer, each chosen
 *            k>1st forbids 2k
 * Range:     i8 n <= 59, i16 n <= 59, i32 n <= 59, i64 n <= 59, i128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *A274688_used = NULL;
static size_t A274688_cap = 0;
static unsigned long long *A274688_terms = NULL;
static size_t A274688_tcap = 0;
static size_t A274688_len = 0;
static size_t A274688_next = 1;

static void A274688_need(size_t m) {
    if (A274688_cap <= m) {
        size_t nc = A274688_cap ? A274688_cap : 1024;
        while (nc <= m) nc <<= 1;
        A274688_used = (unsigned char *)realloc(A274688_used, nc);
        if (!A274688_used) abort();
        memset(A274688_used + A274688_cap, 0, nc - A274688_cap);
        A274688_cap = nc;
    }
}

static unsigned long long A274688_A053661(size_t k) { /* k >= 1 */
    while (A274688_len < k) {
        size_t c = A274688_next;
        A274688_need(c + 1);
        while (A274688_used[c]) {
            ++c;
            A274688_need(c + 1);
        }
        if (A274688_len >= A274688_tcap) {
            A274688_tcap = A274688_tcap ? A274688_tcap * 2 : 64;
            A274688_terms = (unsigned long long *)realloc(A274688_terms, A274688_tcap * sizeof(unsigned long long));
            if (!A274688_terms) abort();
        }
        A274688_terms[A274688_len++] = c;
        A274688_used[c] = 1;
        if (A274688_len > 1) {
            A274688_need(2 * c + 1);
            A274688_used[2 * c] = 1;
        }
        A274688_next = c;
    }
    return A274688_terms[k - 1];
}

seq_t a(idx_t n) {
    seq_t v = (seq_t)(long long)A274688_A053661((size_t)n + 1);
    if (n & 1) return -v;
    return v;
}
