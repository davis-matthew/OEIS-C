/*
 * A264666  Triangle of partial row products of A264662.
 * https://oeis.org/A264666
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Product_{j=1..k} A264662(n,j), where row n of A264662
 *            is the first n primes sorted lexicographically by mirrored
 *            binary; a(n) is T read by rows
 * Range:     u8 n <= 13, u16 n <= 26, u32 n <= 54, u64 n <= 135,
 *            u128 n <= 376, big any n
 * Validated: full, pass, 7875 terms through n = 7875 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t p;
    uint32_t len;
} A264666_info;

static int A264666_cmp(const void *x, const void *y)
{
    const A264666_info *a = (const A264666_info *)x;
    const A264666_info *b = (const A264666_info *)y;
    uint32_t m = a->len < b->len ? a->len : b->len;
    for (uint32_t i = 0; i < m; ++i) {
        uint32_t ba = (a->p >> i) & 1U;
        uint32_t bb = (b->p >> i) & 1U;
        if (ba != bb)
            return ba < bb ? -1 : 1;
    }
    if (a->len != b->len)
        return a->len < b->len ? -1 : 1;
    return 0;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    idx_t r = 1;
    while (r * (r + 1) / 2 < n)
        ++r;
    idx_t k = n - (r - 1) * r / 2;

    A264666_info *arr = (A264666_info *)malloc((size_t)r * sizeof(A264666_info));
    if (!arr)
        return (seq_t)0;

    size_t cnt = 0;
    uint32_t cand = 2;
    while (cnt < (size_t)r) {
        bool isp = true;
        for (uint32_t d = 2; (uint64_t)d * d <= cand; ++d) {
            if (cand % d == 0) { isp = false; break; }
        }
        if (isp) {
            uint32_t t = cand, L = 0;
            while (t) { ++L; t >>= 1; }
            arr[cnt].p = cand;
            arr[cnt].len = L;
            ++cnt;
        }
        ++cand;
    }

    qsort(arr, (size_t)r, sizeof(A264666_info), A264666_cmp);

    seq_t result = 1;
    for (idx_t i = 0; i < k; ++i)
        result *= (seq_t)arr[i].p;

    free(arr);
    return result;
}
