/*
 * A228821  Triangle read by rows in which row n lists the F-ranks of all
 *          compositions of n in nondecreasing order, n >= 0.
 * https://oeis.org/A228821
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabf
 * Formula:   row r (r>=0) lists, in nondecreasing order, the F-ranks 2^(f-1)
 *            - k over all compositions of r+1, where f is the first part and
 *            k the number of parts. a(n) is the (n-2^r)-th entry (0-based) of
 *            row r = floor(log2 n)
 * Range:     i8 n <= 68, i16 n <= 68, i32 n <= 68, i64 n <= 68, i128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct { unsigned f, k; idx_t c; } A228821_pr;

/* returns <0, 0, >0 comparing 2^(f1-1)-k1 with 2^(f2-1)-k2 without overflow */
static int A228821_cmp(const A228821_pr *x, const A228821_pr *y)
{
    if (x->f - 1u <= 40u && y->f - 1u <= 40u) {
        long long a = (1LL << (x->f - 1u)) - (long long)x->k;
        long long b = (1LL << (y->f - 1u)) - (long long)y->k;
        return (a < b) ? -1 : (a > b) ? 1 : 0;
    }
    if (x->f != y->f) return (x->f < y->f) ? -1 : 1;
    if (x->k != y->k) return (x->k > y->k) ? -1 : 1;
    return 0;
}

seq_t a(idx_t n)
{
    static idx_t C[66][66];
    static int init = 0;
    static A228821_pr P[2300];
    unsigned r = 0, N, f, k;
    size_t cnt = 0, i, j2;
    idx_t j, cum = 0;

    if (!init) {
        for (unsigned i2 = 0; i2 < 66; i2++) {
            C[i2][0] = 1;
            for (unsigned t = 1; t <= i2; t++)
                C[i2][t] = C[i2 - 1][t - 1] + (t <= i2 - 1 ? C[i2 - 1][t] : 0);
        }
        init = 1;
    }

    if (n == 0) return (seq_t)0;
    while (r < 63u && (n >> (r + 1u)) != 0) r++;
    j = n - ((idx_t)1 << r);
    N = r + 1u;

    for (f = 1; f <= N; f++) {
        if (f == N) {
            P[cnt].f = f; P[cnt].k = 1; P[cnt].c = 1; cnt++;
        } else {
            for (k = 2; k <= N - f + 1u; k++) {
                P[cnt].f = f; P[cnt].k = k;
                P[cnt].c = C[N - f - 1u][k - 2u];
                cnt++;
            }
        }
    }

    /* insertion sort by value */
    for (i = 1; i < cnt; i++) {
        A228821_pr t = P[i];
        j2 = i;
        while (j2 > 0 && A228821_cmp(&P[j2 - 1], &t) > 0) {
            P[j2] = P[j2 - 1];
            j2--;
        }
        P[j2] = t;
    }

    for (i = 0; i < cnt; i++) {
        cum += P[i].c;
        if (j < cum) {
            seq_t v = (seq_t)1;
            for (unsigned t = 1; t < P[i].f; t++) v *= 2;
            v -= (seq_t)P[i].k;
            return v;
        }
    }
    return (seq_t)0;
}
