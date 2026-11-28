/*
 * A155067  First differences of A031368.
 * https://oeis.org/A155067
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = prime(2n+1) - prime(2n-1) (= A031131(2n-1)), primes from
 *            a sieve
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a155067_pr = NULL;
static size_t a155067_cnt = 0;

static void a155067_build(size_t need)
{
    uint64_t lim = 1024;
    for (;;) {
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) abort();
        memset(comp, 0, (size_t)lim + 1);
        size_t cnt = 0;
        uint64_t i, j;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
                if (i * i <= lim)
                    for (j = i * i; j <= lim; j += i) comp[j] = 1;
            }
        }
        if (cnt >= need) {
            uint64_t *arr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
            if (!arr) abort();
            size_t k = 0;
            for (i = 2; i <= lim; i++)
                if (!comp[i]) arr[k++] = i;
            free(comp);
            free(a155067_pr);
            a155067_pr = arr;
            a155067_cnt = cnt;
            return;
        }
        free(comp);
        lim *= 2;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t need = (size_t)(2 * n + 1);
    if (a155067_cnt < need) a155067_build(need);
    uint64_t d = a155067_pr[2 * n] - a155067_pr[2 * n - 2];
    return (seq_t)d;
}
