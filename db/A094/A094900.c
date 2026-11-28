/*
 * A094900  a(n) = floor( prime(n-1)*A036263(n-2)/ A001223(n-1)).
 * https://oeis.org/A094900
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  sign, less
 * Formula:   a(n) = floor( prime(n-1)*A036263(n-2)/A001223(n-1) ), where
 *            A036263(k) = prime(k)+prime(k+2)-2*prime(k+1), A001223(k) =
 *            prime(k+1)-prime(k)
 * Range:     i8 n <= 17, i16 n <= 60, i32 n <= 60, i64 n <= 60, i128 n <= 60,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a094900_pr = NULL;
static size_t a094900_cnt = 0;

static void a094900_build(size_t need)
{
    uint64_t lim = 1024;
    while (1) {
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) abort();
        memset(comp, 0, (size_t)lim + 1);
        size_t cnt = 0;
        uint64_t i, j;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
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
            free(a094900_pr);
            a094900_pr = arr;
            a094900_cnt = cnt;
            return;
        }
        free(comp);
        lim *= 2;
    }
}

seq_t a(idx_t n)
{
    size_t need = (size_t)n + 2;
    if (a094900_cnt < need) a094900_build(need);
    /* prime(k) = a094900_pr[k-1] */
    uint64_t p1 = a094900_pr[n - 2];   /* prime(n-1) */
    uint64_t q0 = a094900_pr[n - 3];   /* prime(n-2) */
    uint64_t q1 = a094900_pr[n - 2];   /* prime(n-1) */
    uint64_t q2 = a094900_pr[n - 1];   /* prime(n)   */
    seq_t s = (seq_t)q0 + (seq_t)q2 - (seq_t)q1 - (seq_t)q1;
    seq_t den = (seq_t)(q2 - q1);
    seq_t num = (seq_t)p1 * s;
    seq_t q = num / den;
    if (num % den != 0 && num < 0) q--;
    return q;
}
