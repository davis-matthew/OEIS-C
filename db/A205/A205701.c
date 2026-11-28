/*
 * A205701  Prime(A205700(n)), the n-th number s(j) such that 7 divides
 *          s(k)-s(j), where the pairs (k,j) are given by A205698 and A205699.
 * https://oeis.org/A205701
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prime(A205699(n)), where the pairs (k,j) with 7 |
 *            prime(k)-prime(j), j<k, are listed by k then j; computed by
 *            sequential prime generation
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A205701_p = NULL;
static uint64_t *A205701_cum = NULL;
static size_t A205701_len = 0, A205701_cap = 0;
static uint64_t A205701_cnt[7] = {0,0,0,0,0,0,0};

static bool A205701_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static void A205701_gen(void)
{
    uint64_t c;
    if (A205701_len == 0) c = 2;
    else {
        c = A205701_p[A205701_len - 1] + 1;
        if (c > 2 && (c & 1) == 0) c++;
        while (!A205701_isp(c)) c += 2;
    }
    if (A205701_len == A205701_cap) {
        size_t nc = A205701_cap ? A205701_cap * 2 : 64;
        A205701_p = (uint64_t *)realloc(A205701_p, nc * sizeof(uint64_t));
        A205701_cum = (uint64_t *)realloc(A205701_cum, nc * sizeof(uint64_t));
        if (!A205701_p || !A205701_cum) abort();
        A205701_cap = nc;
    }
    unsigned r = (unsigned)(c % 7);
    uint64_t prev = A205701_len ? A205701_cum[A205701_len - 1] : 0;
    A205701_cum[A205701_len] = prev + A205701_cnt[r];
    A205701_cnt[r]++;
    A205701_p[A205701_len] = c;
    A205701_len++;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A205701_len == 0 || A205701_cum[A205701_len - 1] < (uint64_t)n)
        A205701_gen();
    size_t lo = 1, hi = A205701_len;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A205701_cum[mid - 1] >= (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    size_t k = lo;
    uint64_t before = (k >= 2) ? A205701_cum[k - 2] : 0;
    uint64_t want = (uint64_t)n - before;
    unsigned r = (unsigned)(A205701_p[k - 1] % 7);
    uint64_t seen = 0;
    for (size_t j = 1; j < k; j++) {
        if ((unsigned)(A205701_p[j - 1] % 7) == r) {
            seen++;
            if (seen == want) return (seq_t)A205701_p[j - 1];
        }
    }
    return 0;
}
