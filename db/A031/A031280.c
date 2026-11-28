/*
 * A031280  Length of n-th run of digit 4 in A031269.
 * https://oeis.org/A031280
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 4 in the
 *            concatenation of base-5 representations of Fibonacci numbers
 *            F(2), F(3), ... (A031269); computed by generating the digit
 *            string with base-5 big-digit addition
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>

static void A031280_grow(unsigned char **p, size_t oldcap, size_t newcap) {
    unsigned char *q = (unsigned char *)malloc(newcap);
    for (size_t i = 0; i < newcap; i++) q[i] = (i < oldcap) ? (*p)[i] : 0;
    free(*p);
    *p = q;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t cap = 64;
    unsigned char *A = (unsigned char *)malloc(cap);
    unsigned char *B = (unsigned char *)malloc(cap);
    unsigned char *C = (unsigned char *)malloc(cap);
    for (size_t i = 0; i < cap; i++) { A[i] = 0; B[i] = 0; C[i] = 0; }
    A[0] = 1; size_t la = 1;   /* F1 */
    B[0] = 1; size_t lb = 1;   /* F2 */
    unsigned long long run = 0;
    idx_t count = 0;
    seq_t result = 0;
    bool done = false;

    while (!done) {
        for (size_t i = lb; i-- > 0 && !done; ) {
            unsigned char d = B[i];
            if (d == 4) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) { result = (seq_t)run; done = true; }
                run = 0;
            }
        }
        if (done) break;
        if (lb + 2 > cap) {
            size_t nc = cap * 2;
            A31280_dummy:
            A31280_dummy_end:;
            A031280_grow(&A, cap, nc);
            A031280_grow(&B, cap, nc);
            A031280_grow(&C, cap, nc);
            cap = nc;
        }
        unsigned carry = 0;
        for (size_t i = 0; i < lb; i++) {
            unsigned s = (unsigned)B[i] + (i < la ? (unsigned)A[i] : 0u) + carry;
            if (s >= 5) { s -= 5; carry = 1; } else carry = 0;
            C[i] = (unsigned char)s;
        }
        size_t lc = lb;
        if (carry) { C[lc++] = 1; }
        unsigned char *t = A;
        A = B; la = lb;
        B = C; lb = lc;
        C = t;
        for (size_t i = 0; i < cap; i++) C[i] = 0;
    }
    free(A); free(B); free(C);
    return result;
}
