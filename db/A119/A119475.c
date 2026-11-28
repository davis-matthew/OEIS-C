/*
 * A119475  Inverse of permutation sequence A119474.
 * https://oeis.org/A119475
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = position of n in A119474, where A119474(1) = 1 and
 *            A119474(2^m + k) = the A119474(k)-th unused positive integer (1
 *            <= k <= 2^m). Computed by simulating A119474 block by block
 *            while tracking only the values <= B: a value > B never changes
 *            the rank of a smaller unused value. A Fenwick tree f...
 * Range:     u8 n <= 32, u16 n <= 625, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t  *A119475_inv = NULL;   /* inv[v] = position of v, v <= cacheB */
static size_t  A119475_cacheB = 0;

static size_t A119475_select(const int *fw, size_t B, size_t r)
{
    size_t pos = 0, step = 1;
    while ((step << 1) <= B) step <<= 1;
    for (; step; step >>= 1) {
        size_t nx = pos + step;
        if (nx <= B && (size_t)fw[nx] < r) {
            pos = nx;
            r -= (size_t)fw[nx];
        }
    }
    return pos + 1;
}

static void A119475_fw_add(int *fw, size_t B, size_t i, int d)
{
    for (; i <= B; i += i & (~i + 1)) fw[i] += d;
}

static void A119475_compute(size_t B)
{
    seq_t *inv = mem_new(seq_t, B + 1);
    seq_t *Lpos = mem_new(seq_t, B + 1);
    size_t *Lval = (size_t *)malloc((B + 1) * sizeof(size_t));
    int *fw = (int *)calloc(B + 1, sizeof(int));
    size_t Llen = 0, remaining, i;

    for (i = 1; i <= B; i++) A119475_fw_add(fw, B, i, 1);

    /* a(1) = 1 */
    inv[1] = 1;
    A119475_fw_add(fw, B, 1, -1);
    Lpos[0] = 1;
    Lval[0] = 1;
    Llen = 1;
    remaining = B - 1;

    seq_t pw = 1; /* 2^m */
    while (remaining > 0) {
        size_t cnt = Llen;
        for (i = 0; i < cnt && remaining > 0; i++) {
            size_t r = Lval[i];
            if (r <= remaining) {
                size_t v = A119475_select(fw, B, r);
                A119475_fw_add(fw, B, v, -1);
                remaining--;
                seq_t pos = pw + Lpos[i];
                inv[v] = pos;
                Lpos[Llen] = pos;
                Lval[Llen] = v;
                Llen++;
            }
        }
        pw = pw + pw;
    }

    mem_free(Lpos);
    free(Lval);
    free(fw);
    if (A119475_inv) mem_free(A119475_inv);
    A119475_inv = inv;
    A119475_cacheB = B;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if ((size_t)n > A119475_cacheB) {
        size_t B = A119475_cacheB * 2;
        if (B < 64) B = 64;
        if (B < (size_t)n) B = (size_t)n;
        A119475_compute(B);
    }
    return A119475_inv[(size_t)n];
}
