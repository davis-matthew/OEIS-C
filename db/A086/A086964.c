/*
 * A086964  a(A086957(n))=A086958(n), a(A086958(n))=A086957(n),
 *          a(A086959(n))=A086959(n), see A086956.
 * https://oeis.org/A086964
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(A086957(n))=A086958(n), a(A086958(n))=A086957(n),
 *            a(A086959(n))=A086959(n). Computed by simulating A086956
 *            (smallest divisor of m used at most twice before) and swapping
 *            the 1st and 2nd occurrence positions of each value; the 3rd
 *            stays fixed
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *A086964_val = NULL;
static uint8_t *A086964_rank = NULL;
static uint8_t *A086964_cnt = NULL;
static uint64_t *A086964_pos = NULL; /* 3 slots per value */
static uint64_t A086964_cap = 0;
static uint64_t A086964_len = 0;

static void A086964_grow(uint64_t need)
{
    if (need <= A086964_cap) return;
    uint64_t nc = A086964_cap ? A086964_cap : 64;
    while (nc < need) nc <<= 1;
    uint64_t *v = (uint64_t *)realloc(A086964_val, nc * sizeof(uint64_t));
    if (!v) abort();
    A086964_val = v;
    uint8_t *r = (uint8_t *)realloc(A086964_rank, nc);
    if (!r) abort();
    A086964_rank = r;
    uint8_t *c = (uint8_t *)realloc(A086964_cnt, nc);
    if (!c) abort();
    A086964_cnt = c;
    uint64_t *p = (uint64_t *)realloc(A086964_pos, nc * 3 * sizeof(uint64_t));
    if (!p) abort();
    A086964_pos = p;
    memset(A086964_val + A086964_cap, 0, (nc - A086964_cap) * sizeof(uint64_t));
    memset(A086964_rank + A086964_cap, 0, nc - A086964_cap);
    memset(A086964_cnt + A086964_cap, 0, nc - A086964_cap);
    memset(A086964_pos + A086964_cap * 3, 0, (nc - A086964_cap) * 3 * sizeof(uint64_t));
    A086964_cap = nc;
}

static void A086964_step(void)
{
    uint64_t i = A086964_len + 1;
    A086964_grow(i + 2);
    uint64_t best = i;
    for (uint64_t d = 1; d * d <= i; ++d) {
        if (i % d == 0) {
            if (A086964_cnt[d] <= 2 && d < best) best = d;
            uint64_t d2 = i / d;
            if (A086964_cnt[d2] <= 2 && d2 < best) best = d2;
        }
    }
    A086964_cnt[best]++;
    uint8_t r = A086964_cnt[best];
    A086964_val[i] = best;
    A086964_rank[i] = r;
    if (r <= 3) A086964_pos[best * 3 + (r - 1)] = i;
    A086964_len = i;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    uint64_t N = (uint64_t)n;
    A086964_grow(N + 2);
    while (A086964_len < N) A086964_step();
    uint64_t v = A086964_val[N];
    uint8_t r = A086964_rank[N];
    if (r == 1) {
        while (A086964_pos[v * 3 + 1] == 0) A086964_step();
        return (seq_t)A086964_pos[v * 3 + 1];
    }
    if (r == 2) return (seq_t)A086964_pos[v * 3];
    return (seq_t)N;
}
