/*
 * A030724  Numbers k such that A030717(k) = 2.
 * https://oeis.org/A030724
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A030717(k) = 2; computed by generating
 *            A030717 (lists-of-frequencies procedure) and recording positions
 *            of the value 2
 * Range:     u8 n <= 33, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>

static int A030724_cmp(const void *x, const void *y)
{
    size_t p = *(const size_t *)x, q = *(const size_t *)y;
    return (p < q) ? -1 : (p > q);
}

seq_t a(idx_t n)
{
    static bool init = false;
    static size_t *list = NULL, list_len = 0, list_cap = 0;
    static size_t *cnt = NULL, cnt_cap = 0;
    static size_t *keys = NULL, nk = 0, kcap = 0;
    static size_t *pos = NULL, npos = 0, pcap = 0, scanned = 0;

    if (!init) {
        list_cap = 1024;
        list = (size_t *)malloc(list_cap * sizeof(size_t));
        cnt_cap = 1024;
        cnt = (size_t *)calloc(cnt_cap, sizeof(size_t));
        kcap = 1024;
        keys = (size_t *)malloc(kcap * sizeof(size_t));
        pcap = 1024;
        pos = (size_t *)malloc(pcap * sizeof(size_t));
        list[0] = 1; list_len = 1;
        cnt[1] = 1;
        keys[0] = 1; nk = 1;
        init = true;
    }

    while (npos < (size_t)n) {
        /* snapshot frequencies of the distinct values, ascending */
        size_t *freq = (size_t *)malloc(nk * sizeof(size_t));
        for (size_t i = 0; i < nk; ++i) freq[i] = cnt[keys[i]];

        if (list_len + nk > list_cap) {
            while (list_cap < list_len + nk) list_cap <<= 1;
            list = (size_t *)realloc(list, list_cap * sizeof(size_t));
        }
        size_t *newkeys = (size_t *)malloc(nk * sizeof(size_t));
        size_t nn = 0;
        for (size_t i = 0; i < nk; ++i) {
            size_t f = freq[i];
            list[list_len++] = f;
            if (f >= cnt_cap) {
                size_t nc = cnt_cap;
                while (nc <= f) nc <<= 1;
                cnt = (size_t *)realloc(cnt, nc * sizeof(size_t));
                for (size_t j = cnt_cap; j < nc; ++j) cnt[j] = 0;
                cnt_cap = nc;
            }
            if (cnt[f] == 0) newkeys[nn++] = f;
            cnt[f]++;
        }
        if (nn > 0) {
            qsort(newkeys, nn, sizeof(size_t), A030724_cmp);
            if (nk + nn > kcap) {
                while (kcap < nk + nn) kcap <<= 1;
                keys = (size_t *)realloc(keys, kcap * sizeof(size_t));
            }
            /* merge from the back */
            size_t i = nk, j = nn, k = nk + nn;
            while (j > 0) {
                if (i > 0 && keys[i - 1] > newkeys[j - 1]) keys[--k] = keys[--i];
                else keys[--k] = newkeys[--j];
            }
            nk += nn;
        }
        free(freq);
        free(newkeys);

        for (; scanned < list_len; ++scanned) {
            if (list[scanned] == 2) {
                if (npos >= pcap) {
                    pcap <<= 1;
                    pos = (size_t *)realloc(pos, pcap * sizeof(size_t));
                }
                pos[npos++] = scanned + 1;
            }
        }
    }
    return (seq_t)pos[(size_t)n - 1];
}
