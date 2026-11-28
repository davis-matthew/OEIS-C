/*
 * A367359  Value of A121805(k) for k = A367358(n).
 * https://oeis.org/A367359
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, fini, full
 * Formula:   a(n) = A121805(A367358(n)); computed by running the
 *            comma-sequence recurrence a(1)=1, a(k)=a(k-1)+10*(last digit of
 *            a(k-1))+y (y = smallest digit 1..9 equal to the leading digit of
 *            a(k)) until it stops, recording terms where leading digit or
 *            length changes (plus the final term)
 * Range:     u8 n <= 6, u16 n <= 28, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A367359_vals[256];
static unsigned A367359_cnt = 0;
static bool A367359_done = false;

static void A367359_info(uint64_t x, int *lead, int *len)
{
    int l = 1;
    while (x >= 10) { x /= 10; l++; }
    *lead = (int)x;
    *len = l;
}

static void A367359_build(void)
{
    uint64_t prev = 1;
    int plead, plen;
    A367359_info(prev, &plead, &plen);
    A367359_vals[A367359_cnt++] = 1;
    bool lastRecorded = true;
    for (;;) {
        uint64_t base = prev + (prev % 10) * 10;
        uint64_t val = 0;
        for (int d = 1; d <= 9; ++d) {
            uint64_t cand = base + (uint64_t)d;
            int l, ln;
            A367359_info(cand, &l, &ln);
            if (l == d) { val = cand; break; }
        }
        if (val == 0) break;
        int lead, len;
        A367359_info(val, &lead, &len);
        if (lead != plead || len != plen) {
            if (A367359_cnt < 256) A367359_vals[A367359_cnt++] = val;
            lastRecorded = true;
        } else {
            lastRecorded = false;
        }
        prev = val;
        plead = lead;
        plen = len;
    }
    if (!lastRecorded && A367359_cnt < 256)
        A367359_vals[A367359_cnt++] = prev;
    A367359_done = true;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!A367359_done) A367359_build();
    if (n <= (idx_t)A367359_cnt) return (seq_t)A367359_vals[n - 1];
    return (seq_t)0;
}
