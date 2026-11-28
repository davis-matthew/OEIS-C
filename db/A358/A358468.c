/*
 * A358468  Number of 2's that appeared by n-th step when constructing
 *          A030717.
 * https://oeis.org/A358468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 2's in the first list of A030717 after n-1
 *            rounds of the construction (a(1)=0); computed by simulating the
 *            rounds on a sorted value->frequency table
 * Range:     u8 n <= 34, u16 n <= 215, u32 n <= 1024, u64 n <= 1024,
 *            u128 n <= 1024, big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static int A358468_cmp(const void *x, const void *y)
{
    const seq_t *p = (const seq_t *)x;
    const seq_t *q = (const seq_t *)y;
    return (*p < *q) ? -1 : (*p > *q);
}

seq_t a(idx_t n)
{
    static bool init = false;
    static seq_t *keys = NULL, *cnts = NULL;
    static size_t d = 0;
    static seq_t *hist = NULL;
    static size_t hlen = 0, hcap = 0;

    if (!init) {
        keys = mem_new(seq_t, 1);
        cnts = mem_new(seq_t, 1);
        keys[0] = (seq_t)1;
        cnts[0] = (seq_t)1;
        d = 1;
        hcap = 64;
        hist = mem_new(seq_t, hcap);
        hist[0] = (seq_t)0;
        hlen = 1;
        init = true;
    }

    size_t need = (size_t)n;
    while (hlen < need) {
        /* snapshot frequencies in key order */
        seq_t *tmp = mem_new(seq_t, d);
        for (size_t i = 0; i < d; ++i) tmp[i] = cnts[i];
        mem_qsort(tmp, d, sizeof(seq_t), A358468_cmp);

        seq_t *nk = mem_new(seq_t, 2 * d + 1);
        seq_t *nc = mem_new(seq_t, 2 * d + 1);
        size_t m = 0, i = 0, j = 0;
        while (i < d || j < d) {
            seq_t v;
            seq_t add = 0;
            if (j < d && (i >= d || tmp[j] <= keys[i])) {
                v = tmp[j];
                while (j < d && tmp[j] == v) { ++add; ++j; }
            } else {
                v = keys[i];
            }
            seq_t base = 0;
            if (i < d && keys[i] == v) { base = cnts[i]; ++i; }
            nk[m] = v;
            nc[m] = base + add;
            ++m;
        }
        mem_free(tmp);
        mem_free(keys);
        mem_free(cnts);
        keys = nk;
        cnts = nc;
        d = m;

        seq_t twos = 0;
        for (size_t k = 0; k < d; ++k) {
            if (keys[k] == 2) { twos = cnts[k]; break; }
        }
        if (hlen >= hcap) {
            hcap <<= 1;
            hist = mem_resize(seq_t, hist, hcap);
        }
        hist[hlen++] = twos;
    }
    return hist[need - 1];
}
