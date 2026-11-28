/*
 * A382707  a(n) = number of indices k, 1 <= k <= n, such that A064413(k) < k.
 * https://oeis.org/A382707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k : 1 <= k <= n, A064413(k) < k}; EKG sequence computed
 *            by simulation with per-prime pointers to the smallest unused
 *            multiple, then prefix-counted
 * Range:     u8 n <= 3009, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static uint32_t *a382707_cnt = NULL;
static uint64_t a382707_len = 0;

static void a382707_build(uint64_t N)
{
    uint64_t M = 4 * N + 100;
    uint32_t *spf = (uint32_t *)calloc(M + 1, sizeof(uint32_t));
    uint32_t *ptr = (uint32_t *)calloc(M + 1, sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc(M + 1, 1);
    uint32_t *cnt = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint64_t i, j;
    if (!spf || !ptr || !used || !cnt) exit(1);
    for (i = 2; i <= M; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= M; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
            ptr[i] = (uint32_t)i;
        }
    }
    uint32_t prev = 1;
    used[1] = 1;
    cnt[1] = 0;
    for (uint64_t k = 2; k <= N; k++) {
        uint32_t cur;
        if (k == 2) {
            cur = 2;
        } else {
            uint32_t x = prev, best = 0xFFFFFFFFu;
            while (x > 1) {
                uint32_t p = spf[x];
                while (x % p == 0) x /= p;
                uint32_t c = ptr[p];
                while (c <= M && used[c]) c += p;
                ptr[p] = c;
                if (c < best) best = c;
            }
            cur = best;
        }
        used[cur] = 1;
        cnt[k] = cnt[k - 1] + (cur < k ? 1u : 0u);
        prev = cur;
    }
    free(spf);
    free(ptr);
    free(used);
    free(a382707_cnt);
    a382707_cnt = cnt;
    a382707_len = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > a382707_len) {
        uint64_t N = (uint64_t)n * 2;
        if (N < 1024) N = 1024;
        a382707_build(N);
    }
    return (seq_t)a382707_cnt[n];
}
