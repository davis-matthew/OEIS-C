/*
 * A152458  Numbers k that A064413(k) = k.
 * https://oeis.org/A152458
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k with A064413(k) = k; computed by simulating the
 *            EKG sequence (smallest unused multiple of a prime factor of the
 *            previous term) and collecting fixed points
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define FP_N 3000000u
#define FP_L 9000000u

static uint32_t fp_list[4096];
static size_t fp_cnt = 0;
static bool fp_done = false;

static void fp_init(void)
{
    if (fp_done) return;
    fp_done = true;
    uint32_t L = FP_L;
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *ptr = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc(L + 1, 1);
    if (!spf || !ptr || !used) exit(1);
    for (uint32_t i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (uint32_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = i;
            ptr[i] = i;
        }
    }
    fp_list[fp_cnt++] = 1;
    fp_list[fp_cnt++] = 2;
    used[1] = used[2] = 1;
    uint32_t prev = 2;
    for (uint32_t n = 3; n <= FP_N; n++) {
        uint32_t x = prev, best = UINT32_MAX;
        while (x > 1) {
            uint32_t p = spf[x];
            while (x % p == 0) x /= p;
            uint32_t c = ptr[p];
            while (c <= L && used[c]) c += p;
            ptr[p] = c;
            if (c < best) best = c;
        }
        used[best] = 1;
        prev = best;
        if (best == n && fp_cnt < 4096) fp_list[fp_cnt++] = n;
    }
    free(spf); free(ptr); free(used);
}

seq_t a(idx_t n)
{
    fp_init();
    if (n == 0 || n > fp_cnt) return (seq_t)0;
    return (seq_t)fp_list[n - 1];
}
