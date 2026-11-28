/*
 * A319418  Records in A318928, written in base 2.
 * https://oeis.org/A319418
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = decimal digits of the binary expansion of the least k
 *            with A318928(k) = n (a(1) = 1); computed by exact top-down
 *            search over RUNS chains
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 8, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static int A319418_Bmax;
static int **A319418_lv;
static int **A319418_suf;
static int **A319418_w;
static int *A319418_len;
static int *A319418_sum;
static unsigned char *A319418_bits, *A319418_best;
static int A319418_bestB;
static bool A319418_have;

static long A319418_lb(int j, long l, long s)
{
    while (j > 1) {
        long ns = s + l / 2;
        l = s;
        s = ns;
        j--;
        if (s > A319418_Bmax) return s;
    }
    return s;
}

static void A319418_emit(void)
{
    int *L = A319418_lv[1];
    int r = A319418_len[1], B = A319418_sum[1];
    int i, c, pos = 0;
    unsigned char bit = 1;
    if (B > A319418_Bmax) return;
    for (i = 0; i < r; i++) {
        for (c = 0; c < L[i]; c++) A319418_bits[pos++] = bit;
        bit ^= 1;
    }
    if (!A319418_have || B < A319418_bestB ||
        (B == A319418_bestB && memcmp(A319418_bits, A319418_best, (size_t)B) < 0)) {
        memcpy(A319418_best, A319418_bits, (size_t)B);
        A319418_bestB = B;
        A319418_have = true;
    }
}

static void A319418_choose(int k, int t, long P, int prev)
{
    int *L = A319418_lv[k];
    int r = A319418_len[k];
    int *suf = A319418_suf[k];
    int *w = A319418_w[k];
    int wv;
    if (t == r) {
        int *N = A319418_lv[k - 1];
        int i, c, pos = 0;
        for (i = 0; i < r; i++)
            for (c = 0; c < L[i]; c++) N[pos++] = w[i];
        A319418_len[k - 1] = pos;
        A319418_sum[k - 1] = (int)P;
        if (k - 1 == 1) {
            A319418_emit();
        } else {
            int j, *S = A319418_suf[k - 1];
            S[pos] = 0;
            for (j = pos - 1; j >= 0; j--) S[j] = S[j + 1] + N[j];
            A319418_choose(k - 1, 0, 0, 0);
        }
        return;
    }
    for (wv = 1;; wv++) {
        long Pn, sl;
        if (wv == prev) continue;
        Pn = P + (long)wv * L[t];
        sl = Pn + suf[t + 1] + (r - t - 1) / 2;
        if (A319418_lb(k - 1, A319418_sum[k], sl) > A319418_Bmax) break;
        w[t] = wv;
        A319418_choose(k, t + 1, Pn, wv);
    }
}

seq_t a(idx_t n)
{
    int N, Bmax, k, c;
    seq_t v = 0;
    if (n <= 1) return (seq_t)1;
    N = (int)n;
    A319418_have = false;
    for (Bmax = 2; !A319418_have; Bmax++) {
        A319418_Bmax = Bmax;
        A319418_lv = (int **)malloc(sizeof(int *) * (size_t)(N + 1));
        A319418_suf = (int **)malloc(sizeof(int *) * (size_t)(N + 1));
        A319418_w = (int **)malloc(sizeof(int *) * (size_t)(N + 1));
        A319418_len = (int *)malloc(sizeof(int) * (size_t)(N + 1));
        A319418_sum = (int *)malloc(sizeof(int) * (size_t)(N + 1));
        for (k = 0; k <= N; k++) {
            A319418_lv[k] = (int *)malloc(sizeof(int) * (size_t)(Bmax + 2));
            A319418_suf[k] = (int *)malloc(sizeof(int) * (size_t)(Bmax + 3));
            A319418_w[k] = (int *)malloc(sizeof(int) * (size_t)(Bmax + 2));
        }
        A319418_bits = (unsigned char *)malloc((size_t)Bmax + 1);
        A319418_best = (unsigned char *)malloc((size_t)Bmax + 1);

        for (c = 2; c <= Bmax; c++) {
            if (A319418_lb(N, 1, c) > Bmax) break;
            A319418_lv[N][0] = c;
            A319418_len[N] = 1;
            A319418_sum[N] = c;
            if (N == 1) {
                A319418_emit();
            } else {
                A319418_suf[N][1] = 0;
                A319418_suf[N][0] = c;
                A319418_choose(N, 0, 0, 0);
            }
        }

        if (A319418_have) {
            int i;
            for (i = 0; i < A319418_bestB; i++)
                v = v * 10 + (seq_t)A319418_best[i];
        }
        for (k = 0; k <= N; k++) {
            free(A319418_lv[k]);
            free(A319418_suf[k]);
            free(A319418_w[k]);
        }
        free(A319418_lv);
        free(A319418_suf);
        free(A319418_w);
        free(A319418_len);
        free(A319418_sum);
        free(A319418_bits);
        free(A319418_best);
    }
    return v;
}
