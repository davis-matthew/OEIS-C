/*
 * A366805  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366803(i) = A366803(j) for all i, j >= 0.
 * https://oeis.org/A366805
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth transform of A366803 (first-seen values
 *            numbered 1,2,3,...), computed by incremental scan with a table
 *            of distinct values
 * Range:     u8 n <= 83, u16 n <= 2731, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A366803_a(idx_t n)
{
    int ex[70];
    int i;
    for (i = 0; i < 70; i++) ex[i] = 0;

    static int pr[70];
    static int have = 0;
    if (!have) {
        int c = 0, x = 2;
        while (c < 70) {
            int ok = 1;
            for (int j = 0; j < c; j++) {
                if (pr[j] * pr[j] > x) break;
                if (x % pr[j] == 0) { ok = 0; break; }
            }
            if (ok) pr[c++] = x;
            x++;
        }
        have = 1;
    }

    idx_t m = n;
    int k = 1;
    while (m > 0) {
        if (m & 1) { ex[k - 1]++; m = (m - 1) / 2; }
        else { m /= 2; k++; }
    }

    int P[70], E[70], f[70];
    int cnt = 0;
    int total = 0;
    for (i = 0; i < 70; i++) {
        if (ex[i] > 0) {
            P[cnt] = pr[i];
            E[cnt] = ex[i];
            total += ex[i];
            cnt++;
        }
    }
    for (i = 0; i < cnt; i++) f[i] = 0;

    seq_t pos = 0, neg = 0;
    for (;;) {
        seq_t rad = 1;
        int fs = 0;
        for (i = 0; i < cnt; i++) {
            if (f[i] > 0) rad *= (seq_t)P[i];
            fs += f[i];
        }
        seq_t val = 0;
        for (i = 0; i < cnt; i++) {
            if (f[i] > 0) val += (seq_t)f[i] * (rad / (seq_t)P[i]);
        }
        if (((total - fs) & 1) == 0) pos += val;
        else neg += val;

        int j = 0;
        while (j < cnt) {
            if (f[j] < E[j]) { f[j]++; break; }
            f[j] = 0;
            j++;
        }
        if (j >= cnt) break;
    }
    return pos - neg;
}

static seq_t *A366805_res = 0;
static seq_t *A366805_dist = 0;
static size_t A366805_cap = 0;
static size_t A366805_cnt = 0;
static size_t A366805_nd = 0;

seq_t a(idx_t n)
{
    if ((size_t)n >= A366805_cnt) {
        size_t need = (size_t)n + 1;
        if (need > A366805_cap) {
            size_t nc = A366805_cap ? A366805_cap : 256;
            while (nc < need) nc *= 2;
            if (A366805_cap == 0) {
                A366805_res = mem_new(seq_t, nc);
                A366805_dist = mem_new(seq_t, nc);
            } else {
                A366805_res = mem_resize(seq_t, A366805_res, nc);
                A366805_dist = mem_resize(seq_t, A366805_dist, nc);
            }
            A366805_cap = nc;
        }
        for (size_t i = A366805_cnt; i < need; i++) {
            seq_t v = A366803_a((idx_t)i);
            size_t j;
            for (j = 0; j < A366805_nd; j++) {
                if (A366805_dist[j] == v) break;
            }
            if (j == A366805_nd) {
                A366805_dist[A366805_nd++] = v;
            }
            A366805_res[i] = (seq_t)(j + 1);
        }
        A366805_cnt = need;
    }
    return A366805_res[(size_t)n];
}
