/*
 * A189206  Zero-one sequence based on the sequence of odd primes:
 *          a(A065091(k))=a(k); a(v(k))=1-a(k), where v=A065090 and a(1)=0,
 *          a(2)=0.
 * https://oeis.org/A189206
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=a(2)=1; for n>=3, if n is the k-th odd prime (k = pi(n)-1)
 *            then a(n)=a(k), else n = A065090(k) with k = n-pi(n)+1 and
 *            a(n)=1-a(k). Computed by sieve plus table
 * Range:     u8 n <= 135, u16 n <= 135, u32 n <= 135, u64 n <= 135,
 *            u128 n <= 135, big any n
 * Validated: partial, pass, 135 terms through n = 135 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static unsigned char *val = NULL;
    static size_t cap = 0;

    if (n < 1) return (seq_t)0;
    if ((size_t)n > cap || val == NULL) {
        size_t nc = (size_t)n;
        if (nc < 2 * cap) nc = 2 * cap;
        if (nc < 1024) nc = 1024;
        unsigned char *comp = (unsigned char *)calloc(nc + 1, 1);
        unsigned char *nv = (unsigned char *)calloc(nc + 1, 1);
        if (!comp || !nv) {
            free(comp);
            free(nv);
            return (seq_t)0;
        }
        for (size_t i = 2; i * i <= nc; i++) {
            if (!comp[i]) {
                for (size_t j = i * i; j <= nc; j += i) comp[j] = 1;
            }
        }
        nv[1] = 1;
        nv[2] = 1;
        size_t pc = 1; /* pi(2) */
        for (size_t i = 3; i <= nc; i++) {
            size_t k;
            if (!comp[i]) {
                pc++;
                k = pc - 1;
                nv[i] = nv[k];
            } else {
                k = i - pc + 1;
                nv[i] = (unsigned char)(1 - nv[k]);
            }
        }
        free(comp);
        free(val);
        val = nv;
        cap = nc;
    }
    return (seq_t)val[(size_t)n];
}
