/*
 * A078758  Term in A064389 (variation (4) of Recamán's sequence) where n
 *          appears, or 0 if n never appears.
 * https://oeis.org/A078758
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A064389(k) = n; computed by simulating A064389
 *            (a(1)=1, try a(k-1)-m then a(k-1)+m for m = k, k+1, ...) with a bit set of
 *            the values used, until n appears (no step cap: an n that never appears
 *            would not terminate; all n <= 20000 appear by index 1.7e9)
 * Range:     u8 n <= 29, u16 n <= 97, u32 n <= 18210, u64 n <= 18210,
 *            u128 n <= 18210, big n <= 18210
 * Validated: full, timeout, 18210 terms through n = 18210 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A078758_used = NULL;      /* bit set of values seen */
static uint64_t A078758_ucap = 0;          /* in bits */
static uint32_t *A078758_pos = NULL;       /* pos[v] = index of v, v <= poslim */
static uint64_t A078758_poslim = 0;
static uint64_t A078758_cnt = 0;           /* terms generated so far */
static uint64_t A078758_prev = 0;

static void A078758_grow(uint64_t v)
{
    if (v < A078758_ucap) return;
    uint64_t nc = A078758_ucap ? A078758_ucap : (uint64_t)1 << 16;
    while (nc <= v) nc *= 2;
    uint64_t *p = (uint64_t *)realloc(A078758_used, (size_t)(nc / 8));
    if (!p) abort();
    memset(p + A078758_ucap / 64, 0, (size_t)((nc - A078758_ucap) / 8));
    A078758_used = p;
    A078758_ucap = nc;
}

#define A078758_HAS(v) ((A078758_used[(v) >> 6] >> ((v) & 63)) & 1)

static void A078758_record(uint64_t v, uint64_t i)
{
    A078758_grow(v);
    A078758_used[v >> 6] |= (uint64_t)1 << (v & 63);
    if (v <= A078758_poslim && A078758_pos[v] == 0) A078758_pos[v] = (uint32_t)i;
}

static void A078758_step(void)
{
    uint64_t i = A078758_cnt + 1, prev = A078758_prev, m = i, cand;
    for (;;) {
        if (prev > m && !A078758_HAS(prev - m)) { cand = prev - m; break; }
        cand = prev + m;
        A078758_grow(cand);
        if (!A078758_HAS(cand)) break;
        ++m;
    }
    A078758_record(cand, i);
    A078758_prev = cand;
    A078758_cnt = i;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if ((uint64_t)n > A078758_poslim) {            /* (re)start with room for n */
        free(A078758_pos); free(A078758_used);
        A078758_used = NULL; A078758_ucap = 0;
        A078758_poslim = (uint64_t)n < ((uint64_t)1 << 22) ? ((uint64_t)1 << 22) : 2 * (uint64_t)n;
        A078758_pos = (uint32_t *)calloc((size_t)A078758_poslim + 1, sizeof(uint32_t));
        if (!A078758_pos) abort();
        A078758_record(1, 1);
        A078758_prev = 1;
        A078758_cnt = 1;
    }
    while (A078758_pos[n] == 0) A078758_step();
    return (seq_t)A078758_pos[n];
}
