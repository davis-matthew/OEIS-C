/*
 * A205702  prime(k)-prime(j), where the pairs (k,j) are given by A205698 and
 *          A205699.
 * https://oeis.org/A205702
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prime(k) - prime(j), where k = A205698(n), j =
 *            A205699(n); pairs (j<k) with prime(k) == prime(j) (mod 7),
 *            ordered by k then j; computed by sequential prime generation
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A205702_p = NULL;     /* primes, index i-1 for prime(i) */
static uint64_t *A205702_cum = NULL;   /* cum[i-1] = pairs with k <= i */
static size_t A205702_len = 0, A205702_cap = 0;
static uint64_t A205702_cnt[7] = {0,0,0,0,0,0,0};

static bool A205702_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static void A205702_gen(void)
{
    uint64_t c;
    if (A205702_len == 0) c = 2;
    else {
        c = A205702_p[A205702_len - 1] + 1;
        if (c > 2 && (c & 1) == 0) c++;
        while (!A205702_isp(c)) c += 2;
    }
    if (A205702_len == A205702_cap) {
        size_t nc = A205702_cap ? A205702_cap * 2 : 64;
        A205702_p = (uint64_t *)realloc(A205702_p, nc * sizeof(uint64_t));
        A205702_cum = (uint64_t *)realloc(A205702_cum, nc * sizeof(uint64_t));
        if (!A205702_p || !A205702_cum) abort();
        A205702_cap = nc;
    }
    unsigned r = (unsigned)(c % 7);
    uint64_t prev = A205702_len ? A205702_cum[A205702_len - 1] : 0;
    A205702_cum[A205702_len] = prev + A205702_cnt[r];
    A205702_cnt[r]++;
    A205702_p[A205702_len] = c;
    A205702_len++;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A205702_len == 0 || A205702_cum[A205702_len - 1] < (uint64_t)n)
        A205702_gen();
    size_t lo = 1, hi = A205702_len;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A205702_cum[mid - 1] >= (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    size_t k = lo;
    uint64_t before = (k >= 2) ? A205702_cum[k - 2] : 0;
    uint64_t want = (uint64_t)n - before;
    uint64_t pk = A205702_p[k - 1];
    unsigned r = (unsigned)(pk % 7);
    uint64_t seen = 0;
    for (size_t j = 1; j < k; j++) {
        if ((unsigned)(A205702_p[j - 1] % 7) == r) {
            seen++;
            if (seen == want) return (seq_t)(pk - A205702_p[j - 1]);
        }
    }
    return 0;
}
