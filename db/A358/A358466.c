/*
 * A358466  Number of 1's that appeared by n-th step when constructing
 *          A030717.
 * https://oeis.org/A358466
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   let f_k(v) be the number of times v occurs in the first list of
 *            A030717 after k stages (f_0 = {1:1}). Each stage adds the count
 *            f(v) of every distinct value v. a(n) = f_{n-1}(1), computed by
 *            simulating the counts
 * Range:     u8 n <= 30, u16 n <= 209, u32 n <= 1024, u64 n <= 1024,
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

static int A358466_cmp(const void *x, const void *y)
{
    seq_t p = *(const seq_t *)x;
    seq_t q = *(const seq_t *)y;
    return (p < q) ? -1 : (p > q);
}

seq_t a(idx_t n)
{
    static bool init = false;
    static seq_t *K = NULL, *C = NULL, *tmp = NULL, *NK = NULL, *NC = NULL;
    static size_t d = 0, cap = 0;
    static seq_t *res = NULL;
    static size_t rlen = 0, rcap = 0;

    if (!init) {
        cap = 64;
        K = mem_new(seq_t, cap);
        C = mem_new(seq_t, cap);
        tmp = mem_new(seq_t, cap);
        NK = mem_new(seq_t, 2 * cap);
        NC = mem_new(seq_t, 2 * cap);
        K[0] = 1;
        C[0] = 1;
        d = 1;
        rcap = 64;
        res = mem_new(seq_t, rcap);
        res[0] = 1;
        rlen = 1;
        init = true;
    }

    while (rlen < (size_t)n) {
        size_t t = d;
        for (size_t i = 0; i < d; ++i) tmp[i] = C[i];
        mem_qsort(tmp, t, sizeof(seq_t), A358466_cmp);

        size_t i = 0, j = 0, o = 0;
        while (i < d || j < t) {
            bool haveG = j < t;
            seq_t gv = 0, gm = 0;
            size_t je = j;
            if (haveG) {
                gv = tmp[j];
                while (je < t && tmp[je] == gv) je++;
                gm = (seq_t)(je - j);
            }
            if (i < d && (!haveG || K[i] < gv)) {
                NK[o] = K[i]; NC[o] = C[i]; i++; o++;
            } else if (i < d && K[i] == gv) {
                NK[o] = K[i]; NC[o] = C[i] + gm; i++; j = je; o++;
            } else {
                NK[o] = gv; NC[o] = gm; j = je; o++;
            }
        }

        /* swap in new arrays; ensure capacity for next stage */
        if (2 * o > cap) {
            size_t ncap = cap;
            while (ncap < 2 * o) ncap <<= 1;
            seq_t *nK = mem_new(seq_t, ncap);
            seq_t *nC = mem_new(seq_t, ncap);
            seq_t *nt = mem_new(seq_t, ncap);
            seq_t *nNK = mem_new(seq_t, 2 * ncap);
            seq_t *nNC = mem_new(seq_t, 2 * ncap);
            for (size_t x = 0; x < o; ++x) { nK[x] = NK[x]; nC[x] = NC[x]; }
            mem_free(K); mem_free(C); mem_free(tmp); mem_free(NK); mem_free(NC);
            K = nK; C = nC; tmp = nt; NK = nNK; NC = nNC;
            cap = ncap;
        } else {
            seq_t *sk = K, *sc = C;
            K = NK; C = NC;
            NK = sk; NC = sc;
        }
        d = o;

        if (rlen >= rcap) {
            rcap <<= 1;
            res = mem_resize(seq_t, res, rcap);
        }
        res[rlen++] = C[0]; /* key 1 is the smallest, so it is first */
    }

    return res[(size_t)n - 1];
}
