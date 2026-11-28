/*
 * A179997  Where records occur in A179329.
 * https://oeis.org/A179997
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A179329(m) = n-1, where A179329(m) =
 *            number of steps of x -> (x + lpf(x))/2 needed to reach a prime.
 *            Each first time a count is reached is a record, so the records
 *            are 0,1,2,... and a(n) <= 2*a(n-1) - 2, because f(2x-2) = x. The
 *            code searches backwards level by level from t...
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"

static void A179997_push(uint64_t **arr, size_t *cnt, size_t *cap, uint64_t v)
{
    if (*cnt == *cap) {
        *cap *= 2;
        *arr = (uint64_t *)realloc(*arr, *cap * sizeof(uint64_t));
    }
    (*arr)[(*cnt)++] = v;
}

static bool A179997_isp(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t i = 3; i <= n / i; i += 2)
        if (n % i == 0) return false;
    return true;
}

/* smallest x <= B whose step count is exactly K (0 if none) */
static uint64_t A179997_search(unsigned K, uint64_t B)
{
    uint64_t T[70];
    T[K] = B;
    for (unsigned j = K; j >= 1; j--)
        T[j - 1] = (T[j] + isqrt_u64(T[j])) / 2 + 1;

    size_t cap = 16, cnt = 0;
    uint64_t *cur = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t p = 2; p <= T[0]; p++)
        if (A179997_isp(p)) A179997_push(&cur, &cnt, &cap, p);

    for (unsigned j = 1; j <= K && cnt > 0; j++) {
        size_t ncap = 16, ncnt = 0;
        uint64_t *nxt = (uint64_t *)malloc(ncap * sizeof(uint64_t));
        for (size_t i = 0; i < cnt; i++) {
            uint64_t y = cur[i];
            uint64_t t2 = 2 * y;
            uint64_t t = t2;
            uint64_t lim = isqrt_u64(t2);
            for (uint64_t d = 2; d <= lim && d <= t; d += (d == 2 ? 1 : 2)) {
                if (t % d != 0) continue;
                while (t % d == 0) t /= d;
                uint64_t p = d;
                uint64_t x = t2 - p;
                if (x > T[j]) continue;
                if (x / p < p) continue;          /* need p^2 <= x */
                bool ok = true;
                for (uint64_t q = 2; q < p; q += (q == 2 ? 1 : 2))
                    if (x % q == 0) { ok = false; break; }
                if (ok) A179997_push(&nxt, &ncnt, &ncap, x);
            }
        }
        free(cur);
        cur = nxt;
        cnt = ncnt;
    }
    uint64_t best = 0;
    for (size_t i = 0; i < cnt; i++)
        if (best == 0 || cur[i] < best) best = cur[i];
    free(cur);
    return best;
}

seq_t a(idx_t n)
{
    static uint64_t cache[64];
    if (n < 1 || n >= 62) return 0;
    cache[1] = 2;
    for (idx_t k = 2; k <= n; k++) {
        if (cache[k]) continue;
        uint64_t B = 2 * cache[k - 1] - 2;
        if (B < 4) B = 4;
        uint64_t r = 0;
        while (r == 0) {
            r = A179997_search((unsigned)(k - 1), B);
            B *= 2;  /* safety only; the bound above always suffices */
        }
        cache[k] = r;
    }
    return (seq_t)cache[n];
}
