/*
 * A131363  Where record values occur in A131361.
 * https://oeis.org/A131363
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position m (starting at m=0) of the n-th strict record
 *            value in A131361; found by scanning m upward
 * Range:     u8 n <= 12, u16 n <= 20, u32 n <= 46, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A131361_a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    bool digit_present[10] = { false };
    idx_t tmp = n;
    while (tmp > 0) {
        int d = (int)(tmp % 10);
        if (d != 0)
            digit_present[d] = true;
        tmp /= 10;
    }

    idx_t *coins = NULL;
    size_t coin_cnt = 0;
    size_t coin_cap = 0;

    for (int d = 1; d <= 9; ++d) {
        if (!digit_present[d])
            continue;
        idx_t value = d;
        while (value <= n) {
            if (coin_cnt == coin_cap) {
                coin_cap = coin_cap ? coin_cap * 2 : 16;
                idx_t *tmp_ptr = (idx_t *)realloc(coins, coin_cap * sizeof(idx_t));
                if (!tmp_ptr) {
                    free(coins);
                    return (seq_t)0;
                }
                coins = tmp_ptr;
            }
            coins[coin_cnt++] = value;
            if (value > (n - (idx_t)d) / 10)
                break;
            value = value * 10 + (idx_t)d;
        }
    }

    size_t len = (size_t)n + 1;
    seq_t *ways = mem_new(seq_t, len);
    if (!ways) {
        free(coins);
        return (seq_t)0;
    }
    ways[0] = (seq_t)1;

    for (size_t ci = 0; ci < coin_cnt; ++ci) {
        idx_t coin = coins[ci];
        for (idx_t i = coin; i <= n; ++i) {
            ways[i] += ways[i - coin];
        }
    }

    seq_t result = ways[n];
    mem_free(ways);
    free(coins);
    return result;
}

static idx_t *A131363_rec = NULL;
static size_t A131363_cnt = 0;
static size_t A131363_cap = 0;
static idx_t A131363_next = 0;
static seq_t A131363_best = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    while (A131363_cnt < (size_t)n) {
        seq_t v = A131361_a(A131363_next);
        if (A131363_cnt == 0 || v > A131363_best) {
            if (A131363_cnt == A131363_cap) {
                size_t nc = A131363_cap ? A131363_cap * 2 : 64;
                idx_t *p = (idx_t *)realloc(A131363_rec, nc * sizeof(idx_t));
                if (!p)
                    return (seq_t)0;
                A131363_rec = p;
                A131363_cap = nc;
            }
            A131363_rec[A131363_cnt++] = A131363_next;
            A131363_best = v;
        }
        A131363_next++;
    }
    return (seq_t)A131363_rec[n - 1];
}
