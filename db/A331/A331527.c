/*
 * A331527  a(n) is the least positive k such that A100274(n) - k^4 is a fifth
 *          power.
 * https://oeis.org/A331527
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search - enumerate primes p = x^4 + y^5 (x,y >= 1) up to a
 *            growing bound, sort them and remove duplicates; a(n) is the
 *            least x for the n-th such prime (A100274(n))
 * Range:     u8 n <= 977, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

typedef struct { uint64_t v; uint64_t k; } pk_t;

static pk_t *A331527_list = NULL;
static size_t A331527_cnt = 0;
static uint64_t A331527_lim = 0;

static int A331527_cmp(const void *a, const void *b)
{
    const pk_t *p = (const pk_t *)a, *q = (const pk_t *)b;
    if (p->v != q->v) return p->v < q->v ? -1 : 1;
    if (p->k != q->k) return p->k < q->k ? -1 : 1;
    return 0;
}

static void A331527_build(uint64_t limit)
{
    size_t cap = 1024, cnt = 0, i, j;
    pk_t *arr = (pk_t *)malloc(cap * sizeof(pk_t));
    uint64_t x, y;
    for (x = 1; x * x * x * x < limit; x++) {
        uint64_t x4 = x * x * x * x;
        for (y = 1;; y++) {
            uint64_t y5 = y * y * y * y * y;
            if (y5 > limit - x4) break;
            uint64_t s = x4 + y5;
            if (is_prime_u64(s)) {
                if (cnt == cap) {
                    cap *= 2;
                    arr = (pk_t *)realloc(arr, cap * sizeof(pk_t));
                }
                arr[cnt].v = s;
                arr[cnt].k = x;
                cnt++;
            }
        }
    }
    qsort(arr, cnt, sizeof(pk_t), A331527_cmp);
    j = 0;
    for (i = 0; i < cnt; i++) {
        if (j > 0 && arr[j - 1].v == arr[i].v) continue;
        arr[j++] = arr[i];
    }
    free(A331527_list);
    A331527_list = arr;
    A331527_cnt = j;
    A331527_lim = limit;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A331527_lim == 0) A331527_build((uint64_t)1000000);
    while (A331527_cnt < n) A331527_build(A331527_lim * 4);
    return (seq_t)A331527_list[n - 1].k;
}
