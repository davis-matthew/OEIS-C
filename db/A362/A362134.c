/*
 * A362134  Novel terms in A360179, in order of appearance.
 * https://oeis.org/A362134
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   simulation of A360179 (a(1)=1; if a(n-1) is novel,
 *            a(n)=d(a(n-1)); otherwise a(n)=a(n-1)+d(u), u = smallest
 *            unstarred term among a(1..n-2), which is then starred); a(n)
 *            here = n-th novel term of A360179. Only the pool of unstarred
 *            values (a min-heap), a seen-set over values and a sieved
 *            divisor-c...
 * Range:     u8 n <= 222, u16 n <= 22555, u32 n <= 58188, u64 n <= 58188,
 *            u128 n <= 58188, big any n
 * Validated: full, pass, 58188 terms through n = 58188 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *S_nov = NULL;      /* novel terms, 1-based */
static size_t S_novcap = 0;
static idx_t S_novn = 0;

static unsigned char *S_seen = NULL; /* seen[v] for values v < S_vcap */
static uint32_t *S_dt = NULL;        /* divisor counts for v < S_vcap */
static size_t S_vcap = 0;

static uint64_t *S_heap = NULL;      /* min-heap of unstarred values */
static size_t S_heapn = 0, S_heapcap = 0;

static uint64_t S_last = 0, S_second = 0;
static bool S_last_novel = false;
static idx_t S_len = 0;

static void S_ensure_val(uint64_t v)
{
    if (v < (uint64_t)S_vcap) return;
    size_t nc = S_vcap ? S_vcap * 2 : 4096;
    while ((uint64_t)nc <= v) nc *= 2;
    S_seen = (unsigned char *)realloc(S_seen, nc);
    memset(S_seen + S_vcap, 0, nc - S_vcap);
    free(S_dt);
    S_dt = (uint32_t *)calloc(nc, sizeof(uint32_t));
    for (size_t i = 1; i < nc; ++i)
        for (size_t j = i; j < nc; j += i)
            S_dt[j]++;
    S_vcap = nc;
}

static void S_hpush(uint64_t v)
{
    if (S_heapn >= S_heapcap) {
        S_heapcap = S_heapcap ? S_heapcap * 2 : 1024;
        S_heap = (uint64_t *)realloc(S_heap, S_heapcap * sizeof(uint64_t));
    }
    size_t i = S_heapn++;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (v < S_heap[p]) { S_heap[i] = S_heap[p]; i = p; }
        else break;
    }
    S_heap[i] = v;
}

static uint64_t S_hpop(void)
{
    uint64_t top = S_heap[0];
    uint64_t v = S_heap[--S_heapn];
    size_t i = 0;
    while (true) {
        size_t c = 2 * i + 1;
        if (c >= S_heapn) break;
        if (c + 1 < S_heapn && S_heap[c + 1] < S_heap[c]) c++;
        if (S_heap[c] < v) { S_heap[i] = S_heap[c]; i = c; }
        else break;
    }
    if (S_heapn > 0) S_heap[i] = v;
    return top;
}

static void S_add_novel(uint64_t x)
{
    if ((size_t)(S_novn + 2) > S_novcap) {
        S_novcap = S_novcap ? S_novcap * 2 : 1024;
        S_nov = (uint64_t *)realloc(S_nov, S_novcap * sizeof(uint64_t));
    }
    S_nov[++S_novn] = x;
}

seq_t a(idx_t n)
{
    if (S_len == 0) {
        S_ensure_val(1);
        S_seen[1] = 1;
        S_last = 1;
        S_last_novel = true;
        S_len = 1;
        S_add_novel(1);
    }
    while (S_novn < n) {
        if (S_len >= 2) S_hpush(S_second);
        uint64_t x;
        if (S_last_novel) {
            x = S_dt[S_last];
        } else {
            if (S_heapn == 0) break;
            uint64_t u = S_hpop();
            x = S_last + S_dt[u];
        }
        S_ensure_val(x);
        bool novel = !S_seen[x];
        S_seen[x] = 1;
        if (novel) S_add_novel(x);
        S_second = S_last;
        S_last = x;
        S_last_novel = novel;
        S_len++;
    }
    return (seq_t)S_nov[n];
}
