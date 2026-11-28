/*
 * A285321  Square array A(1,k) = A019565(k), A(n,k) = A065642(A(n-1,k)), read
 *          by descending antidiagonals.
 * https://oeis.org/A285321
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(1,k) = A019565(k), A(n,k) = A065642(A(n-1,k)), read by
 *            descending antidiagonals; A065642 is computed by a search for
 *            the next smooth number over the radical's primes
 * Range:     u8 n <= 24, u16 n <= 51, u32 n <= 149, u64 n <= 457,
 *            u128 n <= 1415, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static const unsigned A285321_pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

static unsigned A285321_ps[16];
static int A285321_k;
static seq_t A285321_t;
static seq_t A285321_best;
static bool A285321_have;

static void A285321_go(int i, seq_t cur)
{
    unsigned p = A285321_ps[i];
    int cnt = 0;
    if (i == A285321_k - 1) {
        seq_t c = cur;
        while (c <= A285321_t && cnt < 400) { c = c * p; cnt++; }
        if (c > A285321_t && (!A285321_have || c < A285321_best)) {
            A285321_best = c;
            A285321_have = true;
        }
        return;
    }
    seq_t c = cur;
    for (cnt = 0; cnt < 400; cnt++) {
        if (A285321_have && c > A285321_best) break;
        A285321_go(i + 1, c);
        seq_t nx = c * p;
        if (nx <= c) break;
        c = nx;
    }
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    while ((d * (d + 1)) / 2 < n) d++;
    idx_t row = n - (d * (d - 1)) / 2;
    idx_t col = d + 1 - row;

    /* primes of A019565(col), in descending order */
    unsigned tmp[16];
    int cnt = 0;
    seq_t r = 1;
    for (int b = 0; b < 16; b++) {
        if ((col >> b) & 1) {
            tmp[cnt++] = A285321_pr[b];
            r = r * A285321_pr[b];
        }
    }
    A285321_k = cnt;
    for (int j = 0; j < cnt; j++) A285321_ps[j] = tmp[cnt - 1 - j];

    seq_t t = 1;
    for (idx_t s = 1; s < row; s++) {
        A285321_t = t;
        A285321_have = false;
        A285321_best = 0;
        A285321_go(0, (seq_t)1);
        t = A285321_best;
    }
    return r * t;
}
