/*
 * A071656  Permutation of natural numbers induced by the automorphism
 *          car_cdr_robl! acting on the parenthesizations encoded by A014486.
 * https://oeis.org/A071656
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank in A014486 of f(unrank(n)), where Dyck words are
 *            binary trees (A.B) for "1 A 0 B", and f(nil)=nil, f((A.nil)) =
 *            (nil.A), f((A.B)) = robl((f(A).f(B))) with robl((X.(Y.Z))) =
 *            ((X.Y).Z)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define CCR_MAXN 512
static int ccr_L[CCR_MAXN], ccr_R[CCR_MAXN], ccr_cnt;
static char ccr_bits[200];
static int ccr_len, ccr_pos;
static uint64_t ccr_W[84][84];
static bool ccr_init = false;

static int ccr_mk(int l, int r)
{
    ccr_L[ccr_cnt] = l;
    ccr_R[ccr_cnt] = r;
    return ccr_cnt++;
}

static int ccr_parse(void)
{
    if (ccr_pos < ccr_len && ccr_bits[ccr_pos] == 1) {
        ccr_pos++;
        int a = ccr_parse();
        ccr_pos++;
        int b = ccr_parse();
        return ccr_mk(a, b);
    }
    return 0;
}

static int ccr_f(int t)
{
    if (t == 0) return 0;
    int a = ccr_L[t], b = ccr_R[t];
    if (b == 0) return ccr_mk(0, a);
    int fa = ccr_f(a);
    int fb = ccr_f(b);
    int x = ccr_mk(fa, ccr_L[fb]);
    return ccr_mk(x, ccr_R[fb]);
}

static void ccr_out(int t)
{
    if (t == 0) return;
    ccr_bits[ccr_len++] = 1;
    ccr_out(ccr_L[t]);
    ccr_bits[ccr_len++] = 0;
    ccr_out(ccr_R[t]);
}

seq_t a(idx_t n)
{
    if (!ccr_init) {
        int rem, h;
        for (rem = 0; rem < 84; rem++)
            for (h = 0; h < 84; h++) ccr_W[rem][h] = 0;
        ccr_W[0][0] = 1;
        for (rem = 1; rem < 84; rem++) {
            for (h = 0; h < 83; h++) {
                uint64_t v = ccr_W[rem - 1][h + 1];
                if (h > 0) v += ccr_W[rem - 1][h - 1];
                ccr_W[rem][h] = v;
            }
        }
        ccr_init = true;
    }
    uint64_t r = (uint64_t)n;
    if (r == 0) return (seq_t)0;

    /* find size k */
    uint64_t base = 1;        /* sum of Catalan numbers for sizes < k (k starts at 1) */
    uint64_t c = 1;           /* C_0 */
    int k = 0;
    uint64_t prefix = 1;      /* S(1) = C_0 */
    c = 1;
    k = 1;
    /* c = C_{k-1}; next catalan C_k */
    {
        uint64_t ck = 1;      /* C_0 */
        int j;
        ck = 1;
        for (j = 0; j < 1; j++) ck = ck * 2 * (2 * (uint64_t)j + 1) / ((uint64_t)j + 2);
        /* ck = C_1 */
        while (true) {
            /* count of size k is ck = C_k */
            if (r < prefix + ck) break;
            prefix += ck;
            ck = ck * 2 * (2 * (uint64_t)k + 1) / ((uint64_t)k + 2);
            k++;
        }
    }
    (void)base; (void)c;
    uint64_t rk = r - prefix;

    /* unrank */
    int total = 2 * k;
    int h = 0, pos;
    ccr_len = total;
    for (pos = 0; pos < total; pos++) {
        int rem = total - pos;
        if (h > 0) {
            uint64_t cnt = ccr_W[rem - 1][h - 1];
            if (rk < cnt) {
                ccr_bits[pos] = 0;
                h--;
                continue;
            }
            rk -= cnt;
        }
        ccr_bits[pos] = 1;
        h++;
    }

    ccr_cnt = 1;
    ccr_L[0] = 0; ccr_R[0] = 0;
    ccr_pos = 0;
    int t = ccr_parse();
    int ft = ccr_f(t);
    ccr_len = 0;
    ccr_out(ft);

    /* rank */
    uint64_t rank = 0;
    h = 0;
    for (pos = 0; pos < total; pos++) {
        int rem = total - pos;
        if (ccr_bits[pos] == 1) {
            if (h > 0) rank += ccr_W[rem - 1][h - 1];
            h++;
        } else {
            h--;
        }
    }
    return (seq_t)(prefix + rank);
}
