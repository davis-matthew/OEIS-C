/*
 * A085181  Inverse permutation to A085180.
 * https://oeis.org/A085181
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = d(d-1)/2 + y, where n is the x-th term of block i of
 *            A007001 (blocks 1..s(i)+1), y = #{j<=i : s(j)+1 >= x}, d =
 *            x+y-1; inverse of A085180
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned int *A085181_s = NULL;
static unsigned long long A085181_len = 0, A085181_cap = 0, A085181_next = 1;

static void A085181_ensure(unsigned long long n) {
    if (A085181_s == NULL) {
        A085181_cap = 64;
        A085181_s = (unsigned int *)malloc((size_t)(A085181_cap + 1) * sizeof(unsigned int));
        A085181_s[1] = 1;
        A085181_len = 0;
        A085181_next = 1;
    }
    while (A085181_len < n) {
        unsigned int k = A085181_s[A085181_next];
        unsigned long long need = A085181_len + k + 1;
        if (need > A085181_cap) {
            unsigned long long nc = A085181_cap * 2;
            while (nc < need) nc *= 2;
            A085181_s = (unsigned int *)realloc(A085181_s, (size_t)(nc + 1) * sizeof(unsigned int));
            A085181_cap = nc;
        }
        for (unsigned int j = 1; j <= k + 1; j++) A085181_s[++A085181_len] = j;
        A085181_next++;
    }
}

seq_t a(idx_t n) {
    unsigned long long nn = (unsigned long long)n;
    unsigned long long S = 0, x = 0, i;
    for (i = 1;; i++) {
        A085181_ensure(i);
        unsigned long long len = (unsigned long long)A085181_s[i] + 1;
        if (nn <= S + len) {
            x = nn - S;
            break;
        }
        S += len;
    }
    unsigned long long y = 0;
    for (unsigned long long j = 1; j <= i; j++) {
        if ((unsigned long long)A085181_s[j] + 1 >= x) y++;
    }
    seq_t d = (seq_t)(x + y - 1);
    return d * (d - 1) / 2 + (seq_t)y;
}
