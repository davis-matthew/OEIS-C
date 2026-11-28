/*
 * A065412  a(n) = (A005867(n+1) - A000165(n))/96.
 * https://oeis.org/A065412
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (A005867(n+1) - A000165(n))/96, where A005867(n+1) =
 *            Product_{k=1..n+1} (prime(k)-1) and A000165(n) = 2^n*n!; a(n) =
 *            0 for n < 4. For n >= 4 both terms are divided by 96 up front
 *            (480/96 = 5 and 384/96 = 4), so no intermediate exceeds the
 *            result's size
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 16, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a065412_pr = 0;
static uint64_t a065412_cnt = 0;

static void a065412_ensure(uint64_t need) {
    uint64_t limit, i, j, c;
    unsigned char *comp;
    if (a065412_cnt >= need) return;
    limit = 64;
    for (;;) {
        comp = (unsigned char *)malloc((size_t)limit + 1);
        memset(comp, 0, (size_t)limit + 1);
        c = 0;
        for (i = 2; i <= limit; i++) {
            if (!comp[i]) {
                c++;
                for (j = i * i; j <= limit; j += i) comp[j] = 1;
            }
        }
        if (c >= need) break;
        free(comp);
        limit *= 2;
    }
    free(a065412_pr);
    a065412_pr = (uint64_t *)malloc((size_t)c * sizeof(uint64_t));
    a065412_cnt = 0;
    for (i = 2; i <= limit; i++)
        if (!comp[i]) a065412_pr[a065412_cnt++] = i;
    free(comp);
}

seq_t a(idx_t n) {
    seq_t r, d;
    idx_t k;
    if (n < 4) return 0;
    a065412_ensure((uint64_t)n + 1);
    r = 5;
    for (k = 6; k <= n + 1; k++)
        r *= (seq_t)(a065412_pr[k - 1] - 1);
    d = 4;
    for (k = 5; k <= n; k++)
        d *= (seq_t)2 * (seq_t)k;
    return r - d;
}
