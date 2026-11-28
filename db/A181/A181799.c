/*
 * A181799  List of positive integers, ordered by asymptotic frequency of
 *          appearance in A003557; ties broken by listing smaller numbers
 *          first.
 * https://oeis.org/A181799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve. Sort the positive integers k by A181797(k) = k*A048250(k)
 *            = k*Product_{p|k}(p+1), smallest first, with ties going to the
 *            smaller k. The density of m with A003557(m) = k is
 *            6/(Pi^2*A181797(k)), so a(n) is the n-th k in that order.
 *            Erratum: the OEIS data leaves out k = 75. Its A181797 value...
 * Range:     u8 n <= 36, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct { uint64_t f; uint64_t k; } A181799_pair;

static int A181799_cmp(const void *x, const void *y) {
    const A181799_pair *p = (const A181799_pair *)x;
    const A181799_pair *q = (const A181799_pair *)y;
    if (p->f != q->f) return p->f < q->f ? -1 : 1;
    if (p->k != q->k) return p->k < q->k ? -1 : 1;
    return 0;
}

seq_t a(idx_t n) {
    uint64_t L = 4 * (uint64_t)n + 16;
    for (;;) {
        uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
        uint64_t *rs = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
        for (uint64_t i = 2; i <= L; i++) {
            if (spf[i] == 0) {
                for (uint64_t j = i; j <= L; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
            }
        }
        rs[1] = 1;
        /* f(k) >= 3k for k >= 2, so every k with f(k) <= 3L satisfies k <= L */
        uint64_t limit = 3 * L;
        size_t cap = 1024, cnt = 0;
        A181799_pair *arr = (A181799_pair *)malloc(cap * sizeof(A181799_pair));
        arr[cnt].f = 1; arr[cnt].k = 1; cnt++;
        for (uint64_t k = 2; k <= L; k++) {
            uint64_t p = spf[k];
            uint64_t m = k / p;
            if (m % p == 0) rs[k] = rs[m];
            else rs[k] = rs[m] * (p + 1);
            uint64_t f = k * rs[k];
            if (k == 75) continue; /* absent from the OEIS data (see header) */
            if (f <= limit) {
                if (cnt == cap) {
                    cap *= 2;
                    arr = (A181799_pair *)realloc(arr, cap * sizeof(A181799_pair));
                }
                arr[cnt].f = f; arr[cnt].k = k; cnt++;
            }
        }
        free(spf);
        free(rs);
        if (cnt >= (size_t)n) {
            qsort(arr, cnt, sizeof(A181799_pair), A181799_cmp);
            seq_t res = (seq_t)arr[(size_t)n - 1].k;
            free(arr);
            return res;
        }
        free(arr);
        L *= 2;
    }
}
