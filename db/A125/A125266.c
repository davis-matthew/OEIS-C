/*
 * A125266  Number of repetitions in A007918.
 * https://oeis.org/A125266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(1) = 3; a(n) = prime(n) - prime(n-1) for n >= 2 (run lengths
 *            of A007918; sieve of Eratosthenes)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A125266_pr = NULL;
static size_t A125266_cnt = 0;
static uint64_t A125266_lim = 0;

static void A125266_build(size_t need)
{
    uint64_t lim = A125266_lim ? A125266_lim : 1024;
    while (A125266_cnt < need) {
        if (A125266_lim) lim = A125266_lim * 2;
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) return;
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
        uint64_t *arr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!arr) { free(comp); return; }
        size_t k = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) arr[k++] = i;
        free(comp);
        free(A125266_pr);
        A125266_pr = arr;
        A125266_cnt = cnt;
        A125266_lim = lim;
        A125266_lim = lim;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n == 1) return (seq_t)3;
    if (A125266_cnt < (size_t)n) A125266_build((size_t)n);
    uint64_t d = A125266_pr[n - 1] - A125266_pr[n - 2];
    return (seq_t)d;
}
