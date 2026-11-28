/*
 * A139322  Record values of n in A068307.
 * https://oeis.org/A139322
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th (0-indexed) position m where A068307(m) is a strict
 *            new record (A068307(1)=0 counts as the first); computed by sieve
 *            + convolution, A068307(m) = (T3 + 3*T12 + 2*T111)/6 over ordered
 *            prime sums
 * Range:     u8 n <= 46, u16 n <= 2577, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

static unsigned long long *A139322_rec = NULL;
static size_t A139322_cnt = 0;

static void A139322_build(size_t L)
{
    unsigned char *ip = (unsigned char *)calloc(L + 1, 1);
    size_t *pr = (size_t *)malloc((L + 1) * sizeof(size_t));
    unsigned long long *c2 = (unsigned long long *)calloc(L + 1, sizeof(unsigned long long));
    size_t np = 0, i, j, m;
    unsigned long long best = 0;
    int have = 0;
    size_t cnt = 0;
    if (!ip || !pr || !c2) exit(1);
    for (i = 2; i <= L; i++) ip[i] = 1;
    for (i = 2; i * i <= L; i++)
        if (ip[i])
            for (j = i * i; j <= L; j += i) ip[j] = 0;
    for (i = 2; i <= L; i++)
        if (ip[i]) pr[np++] = i;
    for (i = 0; i < np; i++)
        for (j = 0; j < np && pr[i] + pr[j] <= L; j++)
            c2[pr[i] + pr[j]]++;

    free(A139322_rec);
    A139322_rec = (unsigned long long *)malloc((L + 1) * sizeof(unsigned long long));
    if (!A139322_rec) exit(1);

    for (m = 1; m <= L; m++) {
        unsigned long long t3 = 0, t12 = 0, t111 = 0, v;
        for (i = 0; i < np && pr[i] <= m; i++)
            t3 += c2[m - pr[i]];
        for (i = 0; i < np && 2 * pr[i] <= m; i++)
            if (ip[m - 2 * pr[i]]) t12++;
        if (m % 3 == 0 && ip[m / 3]) t111 = 1;
        v = (t3 + 3 * t12 + 2 * t111) / 6;
        if (!have || v > best) {
            have = 1;
            best = v;
            A139322_rec[cnt++] = m;
        }
    }
    A139322_cnt = cnt;
    free(ip);
    free(pr);
    free(c2);
}

seq_t a(idx_t n)
{
    static size_t L = 0;
    if (L == 0) {
        L = 1024;
        A139322_build(L);
    }
    while ((size_t)n >= A139322_cnt) {
        L *= 2;
        A139322_build(L);
    }
    return (seq_t)A139322_rec[(size_t)n];
}
