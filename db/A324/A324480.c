/*
 * A324480  Consider the numbers on the x-axis in the spiral shown in A274641;
 *          a(n) is the distance from n to the origin, or -1 if n never
 *          appears on the x-axis.
 * https://oeis.org/A324480
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   computed by simulation, not a closed form. Fill the square
 *            spiral of A274641 (0 at the origin, then right 1, up 1, left 2,
 *            down 2, right 3, ...). Each cell gets the smallest nonnegative
 *            number not already in its row, column, diagonal or antidiagonal.
 *            a(n) = |x| where n is placed at (x,0)
 * Range:     u8 n <= 381, u16 n <= 4999, u32 n <= 4999, u64 n <= 4999,
 *            u128 n <= 4999, big any n
 * Validated: full, pass, 5000 terms through n = 4999 (2026-11-26)
 * Helpers:   ctz_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/ctz_u64.h"

typedef struct {
    uint64_t *w;
    uint32_t cap;    /* number of words */
    uint32_t first;  /* first word that is not completely full */
} line_t;

static line_t *rows_ = NULL, *cols_ = NULL, *dg_ = NULL, *ad_ = NULL;
static long Rc_ = 0;

static int32_t *found_ = NULL;
static size_t found_cap_ = 0;

static bool started_ = false;
static long cx_ = 0, cy_ = 0;
static int dir_ = 0;
static long seglen_ = 1, segleft_ = 1;
static int segdone_ = 0;

static void grow_lines(long need)
{
    long newR = Rc_ ? Rc_ : 16;
    while (newR < need) newR *= 2;
    if (newR == Rc_) return;
    line_t *nr = (line_t *)calloc((size_t)(2 * newR + 1), sizeof(line_t));
    line_t *nc = (line_t *)calloc((size_t)(2 * newR + 1), sizeof(line_t));
    line_t *nd = (line_t *)calloc((size_t)(4 * newR + 1), sizeof(line_t));
    line_t *na = (line_t *)calloc((size_t)(4 * newR + 1), sizeof(line_t));
    if (Rc_ > 0) {
        long sh = newR - Rc_;
        long i;
        for (i = 0; i <= 2 * Rc_; i++) {
            nr[i + sh] = rows_[i];
            nc[i + sh] = cols_[i];
        }
        for (i = 0; i <= 4 * Rc_; i++) {
            nd[i + 2 * sh] = dg_[i];
            na[i + 2 * sh] = ad_[i];
        }
        free(rows_); free(cols_); free(dg_); free(ad_);
    }
    rows_ = nr; cols_ = nc; dg_ = nd; ad_ = na;
    Rc_ = newR;
}

static void line_set(line_t *L, uint32_t v)
{
    uint32_t wi = v >> 6;
    if (wi >= L->cap) {
        uint32_t nc = L->cap ? L->cap * 2 : 4;
        while (nc <= wi) nc *= 2;
        L->w = (uint64_t *)realloc(L->w, (size_t)nc * sizeof(uint64_t));
        memset(L->w + L->cap, 0, (size_t)(nc - L->cap) * sizeof(uint64_t));
        L->cap = nc;
    }
    L->w[wi] |= (uint64_t)1 << (v & 63);
    while (L->first < L->cap && L->w[L->first] == ~(uint64_t)0) L->first++;
}

static void place(long x, long y)
{
    long ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    long m = ax > ay ? ax : ay;
    if (m > Rc_) grow_lines(m);
    line_t *L[4];
    L[0] = &rows_[y + Rc_];
    L[1] = &cols_[x + Rc_];
    L[2] = &dg_[x - y + 2 * Rc_];
    L[3] = &ad_[x + y + 2 * Rc_];
    uint32_t start = 0;
    int k;
    for (k = 0; k < 4; k++)
        if (L[k]->first > start) start = L[k]->first;
    uint32_t v = 0;
    uint32_t i;
    for (i = start;; i++) {
        uint64_t o = 0;
        for (k = 0; k < 4; k++)
            if (i < L[k]->cap) o |= L[k]->w[i];
        if (o != ~(uint64_t)0) {
            v = i * 64u + (uint32_t)ctz_u64(~o);
            break;
        }
    }
    for (k = 0; k < 4; k++) line_set(L[k], v);
    if (y == 0) {
        if ((size_t)v >= found_cap_) {
            size_t nc = found_cap_ ? found_cap_ * 2 : 1024;
            while (nc <= (size_t)v) nc *= 2;
            found_ = (int32_t *)realloc(found_, nc * sizeof(int32_t));
            size_t j;
            for (j = found_cap_; j < nc; j++) found_[j] = -1;
            found_cap_ = nc;
        }
        found_[v] = (int32_t)ax;
    }
}

static void step(void)
{
    static const int DX[4] = {1, 0, -1, 0};
    static const int DY[4] = {0, 1, 0, -1};
    cx_ += DX[dir_];
    cy_ += DY[dir_];
    place(cx_, cy_);
    if (--segleft_ == 0) {
        dir_ = (dir_ + 1) & 3;
        if (++segdone_ == 2) {
            segdone_ = 0;
            seglen_++;
        }
        segleft_ = seglen_;
    }
}

seq_t a(idx_t n)
{
    if (!started_) {
        started_ = true;
        grow_lines(16);
        place(0, 0);
    }
    while ((size_t)n >= found_cap_ || found_[(size_t)n] < 0) step();
    return (seq_t)found_[(size_t)n];
}
