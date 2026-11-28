/*
 * A141806  Terms of A024670 that are not in A141805.
 * https://oeis.org/A141806
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number that is both in A024670 (sum of two distinct
 *            positive cubes) and in A031980. A031980 is built by a sieve, and
 *            the result is found by search, with the limit doubled until n
 *            terms are found
 * Range:     u8 none, u16 n <= 95, u32 n <= 2774, u64 n <= 2774,
 *            u128 n <= 2774, big any n
 * Validated: full, pass, 2774 terms through n = 2774 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static unsigned long long *A141806_terms = NULL;
static size_t A141806_cnt = 0;

static void A141806_build(unsigned long long L)
{
    unsigned char *fl = (unsigned char *)calloc((size_t)(L + 1), 1);
    unsigned long long *mem = (unsigned long long *)malloc(sizeof(unsigned long long) * 1000000);
    size_t mcnt = 0, mcap = 1000000;
    unsigned long long x, y, i, j;
    if (!fl || !mem) abort();

    /* flags: 1 = excluded from A031980, 2 = sum of two distinct cubes, 4 = in A031980 */
    for (x = 1; x <= L; ++x) {
        if (fl[x] & 1) continue;
        fl[x] |= 4;
        {
            unsigned long long c = x * x * x;
            if (c <= L) {
                size_t k;
                if (mcnt == mcap) {
                    mcap *= 2;
                    mem = (unsigned long long *)realloc(mem, sizeof(unsigned long long) * mcap);
                    if (!mem) abort();
                }
                for (k = 0; k < mcnt; ++k) {
                    unsigned long long yc = mem[k];
                    unsigned long long s = c + yc;
                    if (s > L) break;   /* mem holds increasing cubes */
                    fl[s] |= 1;
                }
                mem[mcnt++] = c;
            }
        }
    }
    /* mark all sums of two distinct positive cubes */
    for (i = 1; i * i * i * 2 < L + 1 + i * i * i; ++i) {
        unsigned long long ci = i * i * i;
        if (ci + (i + 1) * (i + 1) * (i + 1) > L) break;
        for (j = i + 1; ; ++j) {
            unsigned long long s = ci + j * j * j;
            if (s > L) break;
            fl[s] |= 2;
        }
    }
    (void)y;
    free(A141806_terms);
    {
        size_t cnt = 0;
        for (x = 1; x <= L; ++x)
            if ((fl[x] & 2) && !(fl[x] & 1)) ++cnt;
        A141806_terms = (unsigned long long *)malloc(sizeof(unsigned long long) * (cnt + 1));
        if (!A141806_terms) abort();
        cnt = 0;
        for (x = 1; x <= L; ++x)
            if ((fl[x] & 2) && !(fl[x] & 1)) A141806_terms[cnt++] = x;
        A141806_cnt = cnt;
    }
    free(fl);
    free(mem);
}

seq_t a(idx_t n)
{
    static unsigned long long L = 0;
    if (n == 0) return 0;
    while (A141806_cnt < (size_t)n) {
        L = L ? L * 2 : (1ULL << 20);
        A141806_build(L);
    }
    return (seq_t)A141806_terms[n - 1];
}
