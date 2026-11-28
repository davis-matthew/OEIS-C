/*
 * A243362  Numbers k such that A243361(k) = 123456789.
 * https://oeis.org/A243362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1..3) = 54023, 54203, 500407 (the only composite terms);
 *            afterwards a(n) are the primes whose nonzero digits are 2..9
 *            each exactly once, with any number of zeros, in increasing
 *            order. Computed by search (permutations plus zero placement,
 *            primality test, sort)
 * Range:     u8 none, u16 n <= 2, u32 n <= 27, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static int A243362_cmp(const void *p, const void *q) {
    uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
    return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static bool A243362_next_perm(int *d, int len) {
    int i = len - 2;
    while (i >= 0 && d[i] >= d[i + 1]) i--;
    if (i < 0) return false;
    int j = len - 1;
    while (d[j] <= d[i]) j--;
    int t = d[i]; d[i] = d[j]; d[j] = t;
    for (int l = i + 1, r = len - 1; l < r; l++, r--) {
        t = d[l]; d[l] = d[r]; d[r] = t;
    }
    return true;
}

seq_t a(idx_t n) {
    static const uint64_t comp[3] = {54023ULL, 54203ULL, 500407ULL};
    if (n == 0) return 0;
    if (n <= 3) return (seq_t)comp[n - 1];
    uint64_t k = (uint64_t)(n - 4);

    for (int L = 8; L <= 19; L++) {
        int z = L - 8;
        /* zero-position masks over positions 1..L-1 */
        uint64_t nm = 0;
        uint32_t *masks = NULL;
        {
            uint32_t lim = (uint32_t)1 << (L - 1);
            size_t cap = 0;
            for (uint32_t m = 0; m < lim; m++) {
                int pc = 0;
                for (uint32_t t = m; t; t &= t - 1) pc++;
                if (pc == z) cap++;
            }
            masks = (uint32_t *)malloc(cap * sizeof(uint32_t));
            for (uint32_t m = 0; m < lim; m++) {
                int pc = 0;
                for (uint32_t t = m; t; t &= t - 1) pc++;
                if (pc == z) masks[nm++] = m;
            }
        }
        size_t cap = (size_t)40320 * (size_t)nm;
        uint64_t *buf = (uint64_t *)malloc(cap * sizeof(uint64_t));
        size_t cnt = 0;
        int d[8] = {2, 3, 4, 5, 6, 7, 8, 9};
        do {
            for (uint64_t mi = 0; mi < nm; mi++) {
                uint32_t m = masks[mi];
                uint64_t v = (uint64_t)d[0];
                int idx = 1;
                for (int i = 1; i < L; i++) {
                    if ((m >> (i - 1)) & 1u) v = v * 10;
                    else v = v * 10 + (uint64_t)d[idx++];
                }
                /* digit sum is 44, so never divisible by 3 only if ... just test */
                if (is_prime_u64(v)) buf[cnt++] = v;
            }
        } while (A243362_next_perm(d, 8));
        qsort(buf, cnt, sizeof(uint64_t), A243362_cmp);
        if (k < cnt) {
            uint64_t r = buf[k];
            free(buf);
            free(masks);
            return (seq_t)r;
        }
        k -= cnt;
        free(buf);
        free(masks);
    }
    return 0;
}
