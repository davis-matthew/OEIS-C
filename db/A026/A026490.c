/*
 * A026490  Length of n-th run of identical symbols in A026465.
 * https://oeis.org/A026490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1, a(2n)=A080426(n), a(2n+1)=2 for n>=1; A080426 = lengths
 *            of runs of 3's in the fixed point of 1->131, 3->13331
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned int *A026490_runs = NULL;
static size_t A026490_cnt = 0;

static void A026490_ensure(size_t m)
{
    if (A026490_cnt >= m) return;
    size_t len = 1;
    unsigned char *cur = (unsigned char *)malloc(1);
    cur[0] = 1;
    for (;;) {
        size_t nl = 0;
        for (size_t i = 0; i < len; i++) nl += (cur[i] == 1) ? 3 : 5;
        unsigned char *nx = (unsigned char *)malloc(nl);
        size_t p = 0;
        for (size_t i = 0; i < len; i++) {
            if (cur[i] == 1) { nx[p++] = 1; nx[p++] = 3; nx[p++] = 1; }
            else { nx[p++] = 1; nx[p++] = 3; nx[p++] = 3; nx[p++] = 3; nx[p++] = 1; }
        }
        free(cur);
        cur = nx;
        len = nl;
        /* count runs of 3 */
        size_t c = 0;
        unsigned int r = 0;
        for (size_t i = 0; i < len; i++) {
            if (cur[i] == 3) r++;
            else if (r) { c++; r = 0; }
        }
        if (c >= m) {
            free(A026490_runs);
            A026490_runs = (unsigned int *)malloc(c * sizeof(unsigned int));
            size_t k = 0;
            r = 0;
            for (size_t i = 0; i < len; i++) {
                if (cur[i] == 3) r++;
                else if (r) { A026490_runs[k++] = r; r = 0; }
            }
            A026490_cnt = k;
            free(cur);
            return;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n & 1) return (seq_t)2;
    size_t m = (size_t)(n / 2);
    A026490_ensure(m);
    return (seq_t)A026490_runs[m - 1];
}
