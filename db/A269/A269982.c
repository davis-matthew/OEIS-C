/*
 * A269982  Factorial fractility of n.
 * https://oeis.org/A269982
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   for each 0<m<n, expand t=m/n by the greedy nested-interval step
 *            k = A084558(1/t), t -> ((k+1)!*t - 1)/k. The sequence of k
 *            values is eventually periodic. a(n) = number of distinct tail
 *            cycles (up to rotation) over m = 1..n-1. This is a search with
 *            cycle detection
 * Range:     u8 n <= 22, u16 n <= 500, u32 n <= 500, u64 n <= 500,
 *            u128 n <= 500, big any n
 * Validated: full, pass, 499 terms through n = 500 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static int A269982_minrot(const int *c, int len, int *out)
{
    int best = 0, i, j;
    for (i = 1; i < len; i++) {
        for (j = 0; j < len; j++) {
            int x = c[(i + j) % len], y = c[(best + j) % len];
            if (x != y) {
                if (x < y) best = i;
                break;
            }
        }
    }
    for (j = 0; j < len; j++) out[j] = c[(best + j) % len];
    return len;
}

seq_t a(idx_t n)
{
    size_t cap = 64;
    seq_t *sp = mem_new(seq_t, cap);
    seq_t *sq = mem_new(seq_t, cap);
    int *ks = (int *)malloc(cap * sizeof(int));
    size_t ccap = 16, ccount = 0;
    int **cls = (int **)malloc(ccap * sizeof(int *));
    int *clen = (int *)malloc(ccap * sizeof(int));
    idx_t m;

    for (m = 1; m < n; m++) {
        seq_t p = (seq_t)m, q = (seq_t)n;
        size_t len = 0, i, start = 0;
        seq_t g = gcd(p, q);
        p /= g; q /= g;
        for (;;) {
            bool found = false;
            for (i = 0; i < len; i++) {
                if (sp[i] == p && sq[i] == q) { start = i; found = true; break; }
            }
            if (found) break;
            if (len == cap) {
                cap *= 2;
                sp = mem_resize(seq_t, sp, cap);
                sq = mem_resize(seq_t, sq, cap);
                ks = (int *)realloc(ks, cap * sizeof(int));
            }
            sp[len] = p; sq[len] = q;
            {
                int k = 1;
                seq_t f = 1;
                for (;;) {
                    seq_t f2 = f * (seq_t)(k + 1);
                    if (f2 * p <= q) { k++; f = f2; } else break;
                }
                ks[len] = k;
                {
                    seq_t np = f * (seq_t)(k + 1) * p - q;
                    seq_t nq = (seq_t)k * q;
                    seq_t gg = gcd(np, nq);
                    p = np / gg; q = nq / gg;
                }
            }
            len++;
        }
        {
            int clength = (int)(len - start);
            int *canon = (int *)malloc((size_t)clength * sizeof(int));
            bool dup = false;
            size_t c;
            A269982_minrot(ks + start, clength, canon);
            for (c = 0; c < ccount; c++) {
                if (clen[c] == clength) {
                    int j, same = 1;
                    for (j = 0; j < clength; j++)
                        if (cls[c][j] != canon[j]) { same = 0; break; }
                    if (same) { dup = true; break; }
                }
            }
            if (dup) {
                free(canon);
            } else {
                if (ccount == ccap) {
                    ccap *= 2;
                    cls = (int **)realloc(cls, ccap * sizeof(int *));
                    clen = (int *)realloc(clen, ccap * sizeof(int));
                }
                cls[ccount] = canon;
                clen[ccount] = clength;
                ccount++;
            }
        }
    }
    {
        seq_t res = (seq_t)ccount;
        size_t c;
        for (c = 0; c < ccount; c++) free(cls[c]);
        free(cls); free(clen); free(ks);
        mem_free(sp); mem_free(sq);
        return res;
    }
}
