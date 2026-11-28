/*
 * A145733  Indices of palindromes in A001127.
 * https://oeis.org/A145733
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k+1 where k is the n-th index (k >= 0) such that
 *            A001127(k) is a palindrome; A001127(0) = 1, A001127(k) =
 *            A001127(k-1) + reverse(A001127(k-1)). Computed by iterating with
 *            decimal digit arrays and testing each term (search capped at
 *            20000 steps)
 * Range:     u8 n <= 11, u16 n <= 11, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

#define A145733_MAXK 20000

static unsigned char *a145733_d = NULL;
static unsigned char *a145733_t = NULL;
static size_t a145733_len = 0, a145733_cap = 0;
static unsigned long a145733_k = 0;
static unsigned long a145733_found[256];
static size_t a145733_nf = 0;
static int a145733_init = 0;
static int a145733_done = 0;

static int a145733_pal(void) {
    size_t i, L = a145733_len;
    for (i = 0; i < L / 2; i++)
        if (a145733_d[i] != a145733_d[L - 1 - i]) return 0;
    return 1;
}

static void a145733_start(void) {
    a145733_cap = 64;
    a145733_d = (unsigned char *)malloc(a145733_cap);
    a145733_t = (unsigned char *)malloc(a145733_cap);
    a145733_d[0] = 1;
    a145733_len = 1;
    a145733_k = 0;
    a145733_init = 1;
    a145733_nf = 0;
    a145733_found[a145733_nf++] = 1; /* index 0, shifted by 1 */
}

static void a145733_step(void) {
    size_t i, L = a145733_len;
    unsigned carry = 0;
    if (L + 2 > a145733_cap) {
        a145733_cap = 2 * (L + 2);
        a145733_d = (unsigned char *)realloc(a145733_d, a145733_cap);
        a145733_t = (unsigned char *)realloc(a145733_t, a145733_cap);
    }
    for (i = 0; i < L; i++) {
        unsigned s = (unsigned)a145733_d[i] + (unsigned)a145733_d[L - 1 - i] + carry;
        a145733_t[i] = (unsigned char)(s % 10);
        carry = s / 10;
    }
    if (carry) a145733_t[L++] = (unsigned char)carry;
    {
        unsigned char *t = a145733_d;
        a145733_d = a145733_t;
        a145733_t = t;
    }
    a145733_len = L;
    a145733_k++;
}

seq_t a(idx_t n) {
    if (!a145733_init) a145733_start();
    while (a145733_nf < n && !a145733_done && a145733_nf < 256) {
        if (a145733_k >= A145733_MAXK) { a145733_done = 1; break; }
        a145733_step();
        if (a145733_pal()) a145733_found[a145733_nf++] = a145733_k + 1;
    }
    if (n >= 1 && n <= a145733_nf) return (seq_t)a145733_found[n - 1];
    return (seq_t)0;
}
