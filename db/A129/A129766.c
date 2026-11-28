/*
 * A129766  Triangular array read by rows, made up of traditional exceptional
 *          groups plus A1: as A1,G2,F4,E6,E7,E8 as m(i) exponents as in
 *          A005556, A005763, A005776.
 * https://oeis.org/A129766
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full, tabf, uned
 * Formula:   rows are the exponents m_i of the Weyl groups of A1, G2, F4, E6,
 *            E7, E8. For each type, the positive roots are generated from the
 *            Cartan matrix (root strings: q = p - <beta, alpha_i^vee>). With
 *            c_k = #{positive roots of height k}, exponent k occurs c_k -
 *            c_{k+1} times. The rows are concatenated
 * Range:     u8 n <= 28, u16 n <= 28, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <string.h>

#define RS_MAXR 8
#define RS_MAXROOTS 128
#define RS_MAXH 40

static int rs_terms[64];
static int rs_nterms = 0;
static int rs_done = 0;

static int rs_cartan[RS_MAXR][RS_MAXR];
static int rs_roots[RS_MAXROOTS][RS_MAXR];
static int rs_nroots;

static int rs_find(const int *v, int r)
{
    int i;
    for (i = 0; i < rs_nroots; i++)
        if (memcmp(rs_roots[i], v, sizeof(int) * (size_t)r) == 0) return 1;
    return 0;
}

/* edges: {i, j, C[i][j], C[j][i]} where C[i][j] = <alpha_i, alpha_j^vee> */
static void rs_exponents(int r, const int (*edges)[4], int nedges)
{
    int i, j, k, idx;
    int cnt[RS_MAXH + 2];

    memset(rs_cartan, 0, sizeof(rs_cartan));
    for (i = 0; i < r; i++) rs_cartan[i][i] = 2;
    for (i = 0; i < nedges; i++) {
        rs_cartan[edges[i][0]][edges[i][1]] = edges[i][2];
        rs_cartan[edges[i][1]][edges[i][0]] = edges[i][3];
    }

    rs_nroots = 0;
    for (i = 0; i < r; i++) {
        for (j = 0; j < RS_MAXR; j++) rs_roots[rs_nroots][j] = (i == j);
        rs_nroots++;
    }

    for (idx = 0; idx < rs_nroots; idx++) {
        for (i = 0; i < r; i++) {
            int v[RS_MAXR], p = 0, pairing = 0, q;
            for (;;) {
                memcpy(v, rs_roots[idx], sizeof(v));
                v[i] -= p + 1;
                if (v[i] < 0 || !rs_find(v, r)) break;
                p++;
            }
            for (j = 0; j < r; j++) pairing += rs_roots[idx][j] * rs_cartan[j][i];
            q = p - pairing;
            if (q > 0) {
                memcpy(v, rs_roots[idx], sizeof(v));
                v[i] += 1;
                if (!rs_find(v, r) && rs_nroots < RS_MAXROOTS) {
                    memcpy(rs_roots[rs_nroots], v, sizeof(v));
                    rs_nroots++;
                }
            }
        }
    }

    for (k = 0; k < RS_MAXH + 2; k++) cnt[k] = 0;
    for (idx = 0; idx < rs_nroots; idx++) {
        int h = 0;
        for (j = 0; j < r; j++) h += rs_roots[idx][j];
        if (h <= RS_MAXH) cnt[h]++;
    }
    for (k = 1; k <= RS_MAXH; k++) {
        int m = cnt[k] - cnt[k + 1];
        while (m-- > 0 && rs_nterms < 64) rs_terms[rs_nterms++] = k;
    }
}

static void rs_init(void)
{
    static const int g2[1][4] = { {0, 1, -1, -3} };
    static const int f4[3][4] = { {0, 1, -1, -1}, {1, 2, -2, -1}, {2, 3, -1, -1} };
    static const int e6[5][4] = { {0, 2, -1, -1}, {2, 3, -1, -1}, {3, 4, -1, -1},
                                  {4, 5, -1, -1}, {1, 3, -1, -1} };
    static const int e7[6][4] = { {0, 2, -1, -1}, {2, 3, -1, -1}, {3, 4, -1, -1},
                                  {4, 5, -1, -1}, {5, 6, -1, -1}, {1, 3, -1, -1} };
    static const int e8[7][4] = { {0, 2, -1, -1}, {2, 3, -1, -1}, {3, 4, -1, -1},
                                  {4, 5, -1, -1}, {5, 6, -1, -1}, {6, 7, -1, -1},
                                  {1, 3, -1, -1} };
    rs_nterms = 0;
    rs_exponents(1, g2, 0);   /* A1 */
    rs_exponents(2, g2, 1);   /* G2 */
    rs_exponents(4, f4, 3);   /* F4 */
    rs_exponents(6, e6, 5);   /* E6 */
    rs_exponents(7, e7, 6);   /* E7 */
    rs_exponents(8, e8, 7);   /* E8 */
    rs_done = 1;
}

seq_t a(idx_t n)
{
    if (!rs_done) rs_init();
    if (n < 1 || n > (idx_t)rs_nterms) return (seq_t)0;
    return (seq_t)rs_terms[n - 1];
}
