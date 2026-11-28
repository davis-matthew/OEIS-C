/*
 * A109463  Numbers n such that A112131(n) is a Harshad number and sets a new
 *          record for number of digits.
 * https://oeis.org/A109463
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, more, nonn
 * Formula:   search -- a(n) = Harshad(k) for the n-th k such that A112131(k)
 *            (the concatenation of Harshad(k)..Harshad(k+1)) is a Harshad
 *            number with more digits than every earlier such Harshad
 *            concatenation
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 22, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t rec_arr[1024];
static size_t rec_cnt = 0;
static uint64_t st_k = 0;        /* last integer examined */
static uint64_t st_s = 0;        /* digit sum of st_k */
static uint64_t st_nd = 0;       /* number of digits of st_k */
static uint64_t st_hprev = 0;    /* last Harshad number found */
static uint64_t st_maxd = 0;     /* record digit count */
static uint64_t st_gapS = 0;     /* digit sum of concat from hprev to st_k */
static uint64_t st_gapD = 0;     /* digit count of concat from hprev to st_k */

static uint64_t hs_ndig(uint64_t y)
{
    uint64_t d = 0;
    while (y > 0) { y /= 10; ++d; }
    return d;
}

static void hs_step(void)
{
    ++st_k;
    uint64_t tmp = st_k, t = 0;
    while (tmp % 10 == 0) { ++t; tmp /= 10; }
    st_s = st_s + 1 - 9 * t;
    if (st_k == 1 || (t > 0 && tmp == 1)) ++st_nd;
}

static void hs_advance(void)
{
    for (;;) {
        hs_step();
        st_gapS += st_s;
        st_gapD += st_nd;
        if (st_s == 0 || st_k % st_s != 0) continue;
        bool found = false;
        if (st_hprev != 0 && st_gapD > st_maxd) {
            uint64_t S = st_gapS;
            uint64_t res = 0;
            for (uint64_t x = st_hprev; x <= st_k; ++x) {
                uint64_t d2 = hs_ndig(x);
                uint64_t pm = 1;
                for (uint64_t i = 0; i < d2; ++i) pm = pm * 10 % S;
                res = (res * pm + x % S) % S;
            }
            if (res == 0) {
                st_maxd = st_gapD;
                if (rec_cnt < 1024)
                    rec_arr[rec_cnt++] = st_hprev;
                found = true;
            }
        }
        st_hprev = st_k;
        st_gapS = st_s;
        st_gapD = st_nd;
        if (found) return;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > 1024) return 0;
    while (rec_cnt < (size_t)n) hs_advance();
    return (seq_t)rec_arr[n - 1];
}
