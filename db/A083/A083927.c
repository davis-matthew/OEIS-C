/*
 * A083927  Inverse function of N -> N injection A057123.
 * https://oeis.org/A083927
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k if A057123(k) = n, else 0 (a(0)=0); computed by
 *            unranking the n-th Dyck word (A014486), then binary-searching it
 *            among the sorted binary-tree words 1 L 0 1 R 0 of equal length
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 101 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A83927_MAXK 13

static uint64_t *a83927_lst[A83927_MAXK + 1];
static size_t a83927_len[A83927_MAXK + 1];
static int a83927_built = -1;

static int a83927_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q);
}

static int a83927_build(int k)
{
    while (a83927_built < k) {
        int i = a83927_built + 1;
        if (i == 0) {
            uint64_t *arr = (uint64_t *)malloc(sizeof(uint64_t));
            if (!arr) return 0;
            arr[0] = 0;
            a83927_lst[0] = arr;
            a83927_len[0] = 1;
        } else {
            size_t total = 0, c = 0;
            int j;
            uint64_t *arr;
            for (j = 0; j < i; j++)
                total += a83927_len[j] * a83927_len[i - 1 - j];
            arr = (uint64_t *)malloc(total * sizeof(uint64_t));
            if (!arr) return 0;
            for (j = 0; j < i; j++) {
                int r = i - 1 - j;
                size_t x, y;
                for (x = 0; x < a83927_len[j]; x++) {
                    uint64_t A = ((uint64_t)1 << (4 * j + 1)) | (a83927_lst[j][x] << 1);
                    for (y = 0; y < a83927_len[r]; y++) {
                        uint64_t B = ((uint64_t)1 << (4 * r + 1)) | (a83927_lst[r][y] << 1);
                        arr[c++] = (A << (4 * r + 2)) | B;
                    }
                }
            }
            qsort(arr, total, sizeof(uint64_t), a83927_cmp);
            a83927_lst[i] = arr;
            a83927_len[i] = total;
        }
        a83927_built = i;
    }
    return 1;
}

static uint64_t a83927_W[66][68];
static int a83927_winit = 0;

static void a83927_setup(void)
{
    int r, h;
    if (a83927_winit) return;
    for (r = 0; r < 66; r++)
        for (h = 0; h < 68; h++)
            a83927_W[r][h] = 0;
    a83927_W[0][0] = 1;
    for (r = 1; r < 66; r++)
        for (h = 0; h < 67; h++) {
            uint64_t v = a83927_W[r - 1][h + 1];
            if (h > 0) v += a83927_W[r - 1][h - 1];
            a83927_W[r][h] = v;
        }
    a83927_winit = 1;
}

seq_t a(idx_t n)
{
    uint64_t m, w = 0;
    int k = 1, L, pos, h = 0, kk, j;
    uint64_t idx = 0;
    size_t lo, hi;

    if (n == 0) return (seq_t)0;
    a83927_setup();
    m = (uint64_t)n - 1;
    while (k < 32) {
        uint64_t c = a83927_W[2 * k][0];
        if (m < c) break;
        m -= c;
        k++;
    }
    if (k >= 32) return (seq_t)0;
    L = 2 * k;
    if (L % 4 != 0) return (seq_t)0;
    kk = L / 4;
    if (kk > A83927_MAXK) return (seq_t)0;

    for (pos = 0; pos < L; pos++) {
        int rem = L - pos - 1;
        if (h > 0) {
            uint64_t cnt = a83927_W[rem][h - 1];
            if (m < cnt) {
                w <<= 1;
                h--;
                continue;
            }
            m -= cnt;
        }
        w = (w << 1) | 1;
        h++;
    }

    if (!a83927_build(kk)) return (seq_t)0;
    lo = 0;
    hi = a83927_len[kk];
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a83927_lst[kk][mid] < w) lo = mid + 1;
        else hi = mid;
    }
    if (lo >= a83927_len[kk] || a83927_lst[kk][lo] != w) return (seq_t)0;
    for (j = 0; j < kk; j++) idx += (uint64_t)a83927_len[j];
    idx += (uint64_t)lo;
    return (seq_t)idx;
}
