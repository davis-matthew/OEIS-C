/*
 * A119415  Steps until an EKG sequence starting 1,2,3,...,n merges with the
 *          standard EKG sequence A064413, or 0 if the sequences never merge.
 * https://oeis.org/A119415
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   by simulation. Run the EKG sequence started 1,2,...,n (then
 *            smallest unused term sharing a factor with the previous term)
 *            and the standard EKG sequence A064413 in lockstep. The answer is
 *            the smallest m such that the two sequences agree at every index
 *            j >= m, or 0 if no merge is found within the s...
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define A119415_V (1u << 20)
#define A119415_L 200000u

static uint32_t *A119415_spf = NULL;

static void A119415_init(void)
{
    if (A119415_spf) return;
    A119415_spf = (uint32_t *)calloc(A119415_V + 1, sizeof(uint32_t));
    for (uint32_t i = 2; i <= A119415_V; i++) {
        if (A119415_spf[i] == 0) {
            for (uint32_t j = i; j <= A119415_V; j += i)
                if (A119415_spf[j] == 0) A119415_spf[j] = i;
        }
    }
}

static int A119415_diff;
static unsigned char *A119415_used[2];
static uint32_t *A119415_ptr[2];

static void A119415_mark(int w, uint32_t v)
{
    int before = A119415_used[0][v] != A119415_used[1][v];
    A119415_used[w][v] = 1;
    int after = A119415_used[0][v] != A119415_used[1][v];
    A119415_diff += after - before;
}

/* next term after prev for sequence w; returns 0 on overflow */
static uint32_t A119415_next(int w, uint32_t prev)
{
    uint32_t best = 0xFFFFFFFFu;
    uint32_t x = prev;
    while (x > 1) {
        uint32_t p = A119415_spf[x];
        while (x % p == 0) x /= p;
        uint32_t c = A119415_ptr[w][p];
        while (c <= A119415_V && A119415_used[w][c]) c += p;
        A119415_ptr[w][p] = c;
        if (c < best) best = c;
    }
    if (best > A119415_V) return 0;
    return best;
}

seq_t a(idx_t n)
{
    A119415_init();
    uint32_t N = (uint32_t)n;
    seq_t result = 0;
    uint32_t *bm = (uint32_t *)calloc(A119415_L + 2, sizeof(uint32_t));
    uint32_t *bs = (uint32_t *)calloc(A119415_L + 2, sizeof(uint32_t));
    for (int w = 0; w < 2; w++) {
        A119415_used[w] = (unsigned char *)calloc(A119415_V + 2, 1);
        A119415_ptr[w] = (uint32_t *)malloc((A119415_V + 2) * sizeof(uint32_t));
        for (uint32_t i = 0; i <= A119415_V + 1; i++) A119415_ptr[w][i] = i;
    }
    A119415_diff = 0;

    /* modified sequence: 1..N */
    for (uint32_t i = 1; i <= N; i++) { bm[i] = i; A119415_mark(0, i); }
    /* standard sequence up to index N */
    bs[1] = 1; A119415_mark(1, 1);
    bs[2] = 2; A119415_mark(1, 2);
    bool ok = true;
    for (uint32_t i = 3; i <= N; i++) {
        uint32_t v = A119415_next(1, bs[i - 1]);
        if (!v) { ok = false; break; }
        bs[i] = v; A119415_mark(1, v);
    }
    if (ok) {
        uint32_t t = N;
        for (;;) {
            if (A119415_diff == 0 && bm[t] == bs[t]) {
                uint32_t m = t;
                while (m > 1 && bm[m - 1] == bs[m - 1]) m--;
                result = (seq_t)m;
                break;
            }
            if (t >= A119415_L) break;
            uint32_t v1 = A119415_next(0, bm[t]);
            uint32_t v2 = A119415_next(1, bs[t]);
            if (!v1 || !v2) break;
            t++;
            bm[t] = v1; A119415_mark(0, v1);
            bs[t] = v2; A119415_mark(1, v2);
        }
    }
    free(bm); free(bs);
    for (int w = 0; w < 2; w++) { free(A119415_used[w]); free(A119415_ptr[w]); }
    return result;
}
