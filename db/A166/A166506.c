/*
 * A166506  Indices of terms in A166504 which are not in A152242.
 * https://oeis.org/A166506
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = index k of the n-th slime number A166504(k) that is not
 *            in A152242 (search: generate slime numbers in order, test for a
 *            concatenation of primes with no leading zeros)
 * Range:     u8 n <= 14, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint8_t *A166506_flag = NULL;   /* flag[v]=1 if v is slime */
static uint64_t A166506_cap = 0;
static uint64_t A166506_cur = 2;
static uint64_t A166506_count = 0;     /* slime numbers found so far */
static uint64_t *A166506_res = NULL;
static uint64_t A166506_nres = 0, A166506_rcap = 0;

static bool A166506_concat(uint64_t v)
{
    unsigned d[24];
    bool memo[25];
    int len = 0, i, pos, j;
    uint64_t t = v;
    while (t > 0) { d[len++] = (unsigned)(t % 10); t /= 10; }
    for (i = 0; i < len / 2; i++) {
        unsigned x = d[i]; d[i] = d[len - 1 - i]; d[len - 1 - i] = x;
    }
    for (i = 0; i <= len; i++) memo[i] = false;
    memo[len] = true;
    for (pos = len - 1; pos >= 0; pos--) {
        uint64_t sub = 0;
        if (d[pos] == 0) continue;
        for (j = pos + 1; j <= len; j++) {
            sub = sub * 10 + d[j - 1];
            if (memo[j] && is_prime_u64(sub)) { memo[pos] = true; break; }
        }
    }
    return memo[0];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A166506_nres < (uint64_t)n) {
        uint64_t cur = A166506_cur++;
        bool ok = false;
        if (cur >= A166506_cap) {
            uint64_t nc = A166506_cap ? A166506_cap * 2 : 1024;
            uint8_t *tmp = (uint8_t *)realloc(A166506_flag, nc);
            if (!tmp) exit(1);
            for (uint64_t k = A166506_cap; k < nc; k++) tmp[k] = 0;
            A166506_flag = tmp;
            A166506_cap = nc;
        }
        if (is_prime_u64(cur)) ok = true;
        else {
            uint64_t div = 10;
            while (div <= cur) {
                if (A166506_flag[cur / div] && A166506_flag[cur % div]) { ok = true; break; }
                div *= 10;
            }
        }
        if (!ok) continue;
        A166506_flag[cur] = 1;
        A166506_count++;
        if (!A166506_concat(cur)) {
            if (A166506_nres >= A166506_rcap) {
                uint64_t nc = A166506_rcap ? A166506_rcap * 2 : 64;
                uint64_t *tmp = (uint64_t *)realloc(A166506_res, nc * sizeof(uint64_t));
                if (!tmp) exit(1);
                A166506_res = tmp;
                A166506_rcap = nc;
            }
            A166506_res[A166506_nres++] = A166506_count;
        }
    }
    return (seq_t)A166506_res[n - 1];
}
