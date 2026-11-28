/*
 * A038639  Numbers k such that k-th and (k+1)-st term of A038593 differ by 8.
 * https://oeis.org/A038639
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- walk A038593 (differences x^3 - y^3, x > y > 0, that
 *            have at most 3 representations) in increasing order, window by
 *            window, and list each k with A038593(k+1) - A038593(k) = 8
 * Range:     u8 n <= 7, u16 n <= 416, u32 n <= 500, u64 n <= 500,
 *            u128 n <= 500, big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A038639_ks = NULL;     /* found k's */
static size_t A038639_kc = 0, A038639_kcap = 0;
static uint64_t *A038639_ynext = NULL;  /* ynext[d-1] = next y for x - y = d */
static size_t A038639_dcnt = 0, A038639_dcap = 0;
static uint64_t A038639_lo = 1;          /* values < lo already processed */
static uint64_t A038639_vcount = 0;      /* number of A038593 terms seen */
static uint64_t A038639_prev = 0;
static bool A038639_have_prev = false;
static uint64_t *A038639_buf = NULL;
static size_t A038639_bcap = 0;

static uint64_t A038639_val(uint64_t d, uint64_t y)
{
    /* (y+d)^3 - y^3 */
    return d * (3 * y * y + 3 * y * d + d * d);
}

static int A038639_cmp(const void *p, const void *q)
{
    uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
    return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static void A038639_push_buf(size_t *bc, uint64_t v)
{
    if (*bc >= A038639_bcap) {
        A038639_bcap = A038639_bcap ? A038639_bcap * 2 : 1024;
        A038639_buf = (uint64_t *)realloc(A038639_buf, A038639_bcap * sizeof(uint64_t));
    }
    A038639_buf[(*bc)++] = v;
}

static void A038639_push_k(uint64_t k)
{
    if (A038639_kc >= A038639_kcap) {
        A038639_kcap = A038639_kcap ? A038639_kcap * 2 : 256;
        A038639_ks = (uint64_t *)realloc(A038639_ks, A038639_kcap * sizeof(uint64_t));
    }
    A038639_ks[A038639_kc++] = k;
}

/* process all differences of cubes in [lo, hi) */
static void A038639_window(uint64_t hi)
{
    /* activate new d's whose smallest value (y = 1) is below hi */
    while (A038639_val((uint64_t)A038639_dcnt + 1, 1) < hi) {
        if (A038639_dcnt >= A038639_dcap) {
            A038639_dcap = A038639_dcap ? A038639_dcap * 2 : 256;
            A038639_ynext = (uint64_t *)realloc(A038639_ynext, A038639_dcap * sizeof(uint64_t));
        }
        A038639_ynext[A038639_dcnt++] = 1;
    }
    size_t bc = 0;
    for (size_t i = 0; i < A038639_dcnt; ++i) {
        uint64_t d = (uint64_t)i + 1;
        uint64_t y = A038639_ynext[i];
        uint64_t v;
        while ((v = A038639_val(d, y)) < hi) {
            A038639_push_buf(&bc, v);
            ++y;
        }
        A038639_ynext[i] = y;
    }
    if (bc > 1) qsort(A038639_buf, bc, sizeof(uint64_t), A038639_cmp);
    for (size_t i = 0; i < bc; ) {
        size_t j = i + 1;
        while (j < bc && A038639_buf[j] == A038639_buf[i]) ++j;
        if (j - i <= 3) {
            uint64_t v = A038639_buf[i];
            A038639_vcount++;
            if (A038639_have_prev && v - A038639_prev == 8)
                A038639_push_k(A038639_vcount - 1);
            A038639_prev = v;
            A038639_have_prev = true;
        }
        i = j;
    }
    A038639_lo = hi;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while ((idx_t)A038639_kc < n) {
        uint64_t w = A038639_lo / 4;
        if (w < ((uint64_t)1 << 16)) w = (uint64_t)1 << 16;
        A038639_window(A038639_lo + w);
    }
    return (seq_t)A038639_ks[n - 1];
}
