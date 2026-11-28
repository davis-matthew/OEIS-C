/*
 * A308181  Triangle in A274650 read by upwards antidiagonals.
 * https://oeis.org/A308181
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(s-k,k) where T is A274650 (least nonnegative integer
 *            not repeated in any row, column, diagonal or antidiagonal), read
 *            by upward antidiagonals s=0,1,..., k=0..floor(s/2); computed by
 *            greedy construction
 * Range:     u8 n <= 10200, u16 n <= 10200, u32 n <= 10200, u64 n <= 10200,
 *            u128 n <= 10200, big any n
 * Validated: full, pass, 10201 terms through n = 10200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>

#define R_MAX 512
#define V_MAX 4096
#define D_MAX (2*R_MAX)

static unsigned char u_row[R_MAX][V_MAX];
static unsigned char u_col[R_MAX][V_MAX];
static unsigned char u_dia[D_MAX][V_MAX];
static unsigned char u_ant[D_MAX][V_MAX];
static unsigned short tri_[R_MAX][R_MAX];
static int built_ = 0;

static void build_row_(int r)
{
    for (int k = 0; k <= r; ++k) {
        int d = r - k + R_MAX;
        int an = r + k;
        int v = 0;
        while (u_row[r][v] || u_col[k][v] || u_dia[d][v] || u_ant[an][v]) ++v;
        tri_[r][k] = (unsigned short)v;
        u_row[r][v] = u_col[k][v] = u_dia[d][v] = u_ant[an][v] = 1;
    }
    built_++;
}

seq_t a(idx_t n)
{
    unsigned long long m = (unsigned long long)n;
    unsigned long long s = 0;
    while (m >= s / 2 + 1) { m -= s / 2 + 1; ++s; }
    if (s >= R_MAX) abort();
    while (built_ <= (int)s) build_row_(built_);
    int k = (int)m;
    return (seq_t)tri_[(int)s - k][k];
}
