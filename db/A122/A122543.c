/*
 * A122543  A122537(n)/n.
 * https://oeis.org/A122543
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A122537(n)/n, where A122537(1) = 1 and, for n > 1,
 *            A122537(n) is the smallest multiple of n greater than
 *            A122537(n-1) that is not A122537(i)+A122537(j) for any i, j <=
 *            n-1 (computed by search with a sum bitmap)
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#define A122543_MAX 10001

static uint64_t A122543_t[A122543_MAX];
static uint64_t A122543_cnt = 0;
static uint64_t *A122543_bm = NULL;
static uint64_t A122543_bits = 0;

static void A122543_ensure(uint64_t need)
{
    if (need < A122543_bits) return;
    uint64_t nb = A122543_bits ? A122543_bits << 1 : 64;
    while (nb <= need) nb <<= 1;
    uint64_t *tmp = (uint64_t *)realloc(A122543_bm, (size_t)(nb >> 6) * sizeof(uint64_t));
    if (!tmp) abort();
    for (uint64_t i = A122543_bits >> 6; i < (nb >> 6); ++i) tmp[i] = 0;
    A122543_bm = tmp;
    A122543_bits = nb;
}

static void A122543_set(uint64_t v)
{
    A122543_ensure(v);
    A122543_bm[v >> 6] |= 1ULL << (v & 63);
}

static bool A122543_get(uint64_t v)
{
    if (v >= A122543_bits) return false;
    return (A122543_bm[v >> 6] >> (v & 63)) & 1ULL;
}

seq_t a(idx_t n)
{
    if (n < 1 || n > A122543_MAX - 1) return (seq_t)0;
    if (A122543_cnt == 0) {
        A122543_t[1] = 1;
        A122543_set(2);
        A122543_cnt = 1;
    }
    while (A122543_cnt < n) {
        uint64_t k = A122543_cnt + 1;
        uint64_t prev = A122543_t[k - 1];
        uint64_t cand = (prev / k + 1) * k;
        while (A122543_get(cand)) cand += k;
        A122543_t[k] = cand;
        for (uint64_t i = 1; i <= k; ++i) A122543_set(cand + A122543_t[i]);
        A122543_cnt = k;
    }
    return (seq_t)(A122543_t[n] / (uint64_t)n);
}
