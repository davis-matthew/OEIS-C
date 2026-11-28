/*
 * A337476  Position of the first occurrence of n in A337474.
 * https://oeis.org/A337476
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with A337474(m) = n; computed by search over
 *            primes m=prime(k) (a(0)=1). A337474(prime(k)) = least j with
 *            prod_{i=j}^{j+k-1} (1+1/prime(i)) < 2 (indices from 0)
 * Range:     u8 n <= 6, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A337476_LIM 1500000u
#define A337476_MAXV 256

static uint32_t *A337476_pr = 0;
static long double *A337476_P = 0;   /* P[i] = prod_{t<i} (1+1/pr[t]) */
static size_t A337476_cnt = 0;
static uint32_t A337476_first[A337476_MAXV];
static size_t A337476_k = 0;         /* number of primes already scanned */

static void A337476_init(void)
{
    if (A337476_pr) return;
    unsigned char *comp = (unsigned char *)calloc(A337476_LIM + 1, 1);
    size_t cnt = 0;
    uint32_t i, j;
    for (i = 2; i <= A337476_LIM; i++) {
        if (!comp[i]) {
            cnt++;
            if ((uint64_t)i * i <= A337476_LIM)
                for (j = i * i; j <= A337476_LIM; j += i) comp[j] = 1;
        }
    }
    A337476_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    A337476_P = (long double *)malloc((cnt + 1) * sizeof(long double));
    cnt = 0;
    for (i = 2; i <= A337476_LIM; i++)
        if (!comp[i]) A337476_pr[cnt++] = i;
    free(comp);
    A337476_cnt = cnt;
    A337476_P[0] = 1.0L;
    for (size_t t = 0; t < cnt; t++)
        A337476_P[t + 1] = A337476_P[t] * (1.0L + 1.0L / (long double)A337476_pr[t]);
    for (int v = 0; v < A337476_MAXV; v++) A337476_first[v] = 0;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n >= A337476_MAXV) return (seq_t)0;
    A337476_init();
    while (A337476_first[n] == 0) {
        if (A337476_k + 300 >= A337476_cnt) return (seq_t)0;
        size_t k = ++A337476_k;      /* prime(k) = pr[k-1] */
        size_t j = 0;
        for (;;) {
            long double r = A337476_P[j + k] / A337476_P[j];
            if (r < 2.0L - 1e-12L) break;
            j++;
            if (j + k >= A337476_cnt) break;
        }
        if (j < A337476_MAXV && A337476_first[j] == 0)
            A337476_first[j] = A337476_pr[k - 1];
    }
    return (seq_t)A337476_first[n];
}
