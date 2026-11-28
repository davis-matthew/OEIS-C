/*
 * A227633  Where record values occur in A227617.
 * https://oeis.org/A227633
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search -- generate A100707 (a(1)=1; subtract the smallest unused
 *            k giving a new positive value, else add the smallest unused k
 *            giving a new value) and record each value v that appears when v
 *            equals the smallest value not yet seen; such v are exactly the
 *            records of A227617 (first-occurrence indices)
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 17, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A227633_seen = 0;   /* bitset of values already in A100707 */
static uint64_t *A227633_used = 0;   /* bitset of differences already used  */
static uint64_t A227633_capw = 0;    /* capacity in 64-bit words            */
static uint64_t A227633_cur = 0, A227633_low = 1, A227633_mex = 1;
static uint64_t *A227633_rec = 0;
static uint64_t A227633_nrec = 0, A227633_reccap = 0;

#define A227633_TST(b, i) (((b)[(i) >> 6] >> ((i) & 63)) & 1ULL)
#define A227633_SET(b, i) ((b)[(i) >> 6] |= (1ULL << ((i) & 63)))

static void A227633_ensure(uint64_t v)
{
    uint64_t needw = (v >> 6) + 1;
    if (needw <= A227633_capw) return;
    uint64_t nc = A227633_capw ? A227633_capw : 1024;
    while (nc < needw) nc *= 2;
    uint64_t *ns = (uint64_t *)realloc(A227633_seen, nc * sizeof(uint64_t));
    if (!ns) abort();
    A227633_seen = ns;
    uint64_t *nu = (uint64_t *)realloc(A227633_used, nc * sizeof(uint64_t));
    if (!nu) abort();
    A227633_used = nu;
    memset(A227633_seen + A227633_capw, 0, (nc - A227633_capw) * sizeof(uint64_t));
    memset(A227633_used + A227633_capw, 0, (nc - A227633_capw) * sizeof(uint64_t));
    A227633_capw = nc;
}

static void A227633_push(uint64_t v)
{
    if (A227633_nrec == A227633_reccap) {
        A227633_reccap = A227633_reccap ? A227633_reccap * 2 : 64;
        A227633_rec = (uint64_t *)realloc(A227633_rec, A227633_reccap * sizeof(uint64_t));
        if (!A227633_rec) abort();
    }
    A227633_rec[A227633_nrec++] = v;
}

static void A227633_step(void)
{
    uint64_t M = A227633_cur, k, cand = 0;
    int found = 0;
    k = A227633_low;
    while (k < M) {
        uint64_t w = ~A227633_used[k >> 6] >> (k & 63);
        if (w == 0) { k = (k | 63) + 1; continue; }
        k += (uint64_t)__builtin_ctzll(w);
        if (k >= M) break;
        cand = M - k;
        if (!A227633_TST(A227633_seen, cand)) { found = 1; break; }
        k++;
    }
    if (!found) {
        k = A227633_low;
        for (;;) {
            A227633_ensure(M + k + 64);
            uint64_t w = ~A227633_used[k >> 6] >> (k & 63);
            if (w == 0) { k = (k | 63) + 1; continue; }
            k += (uint64_t)__builtin_ctzll(w);
            A227633_ensure(M + k);
            cand = M + k;
            if (!A227633_TST(A227633_seen, cand)) break;
            k++;
        }
    }
    A227633_SET(A227633_used, k);
    A227633_SET(A227633_seen, cand);
    A227633_cur = cand;
    while (A227633_TST(A227633_used, A227633_low)) {
        A227633_low++;
        A227633_ensure(A227633_low);
    }
    if (cand == A227633_mex) {
        A227633_push(cand);
        while (A227633_TST(A227633_seen, A227633_mex)) {
            A227633_mex++;
            A227633_ensure(A227633_mex);
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!A227633_seen) {
        A227633_ensure(65536);
        A227633_SET(A227633_seen, 1);
        A227633_cur = 1;
        A227633_push(1);
        A227633_mex = 2;
    }
    while (A227633_nrec < (uint64_t)n)
        A227633_step();
    return (seq_t)A227633_rec[n - 1];
}
