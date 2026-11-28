/*
 * A036273  Absolute values of differences of A036272.
 * https://oeis.org/A036273
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = |A036272(n) - A036272(n+1)|, A036272(k) = ||s(k)| -
 *            |s(k+1)||, s(k) = p_{k+2} - 2p_{k+1} + p_k, p_0 = 2 (sieve)
 * Range:     u8 n <= 92, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 92 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *A036273_pl = NULL;
static size_t A036273_pc = 0;

static void A036273_build(uint64_t need)
{
    uint64_t limit = 1000;
    if (need > 10) limit = need * 20 + 1000;
    for (;;) {
        uint8_t *b = (uint8_t *)malloc((size_t)limit + 1);
        memset(b, 1, (size_t)limit + 1);
        b[0] = 0; b[1] = 0;
        for (uint64_t i = 2; i * i <= limit; ++i)
            if (b[i])
                for (uint64_t j = i * i; j <= limit; j += i) b[j] = 0;
        size_t cnt = 0;
        for (uint64_t i = 2; i <= limit; ++i) if (b[i]) ++cnt;
        if (cnt >= need) {
            uint64_t *nl = (uint64_t *)malloc(cnt * sizeof(uint64_t));
            size_t pos = 0;
            for (uint64_t i = 2; i <= limit; ++i) if (b[i]) nl[pos++] = i;
            free(b);
            free(A036273_pl);
            A036273_pl = nl;
            A036273_pc = cnt;
            return;
        }
        free(b);
        limit *= 2;
    }
}

static int64_t A036273_s(uint64_t k)
{
    int64_t d = (int64_t)A036273_pl[k + 2] - 2 * (int64_t)A036273_pl[k + 1] + (int64_t)A036273_pl[k];
    return d < 0 ? -d : d;
}

seq_t a(idx_t n)
{
    if (A036273_pc < (size_t)n + 5) A036273_build((uint64_t)n + 5);
    int64_t s0 = A036273_s(n), s1 = A036273_s(n + 1), s2 = A036273_s(n + 2);
    int64_t x = s0 - s1; if (x < 0) x = -x;
    int64_t y = s1 - s2; if (y < 0) y = -y;
    int64_t z = x - y; if (z < 0) z = -z;
    return (seq_t)z;
}
