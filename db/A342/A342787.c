/*
 * A342787  a(n) is the position in A342753 of the binary complement of the
 *          n-th word in A342753.
 * https://oeis.org/A342787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   the n-th word w(m) of A342753 is found from w(1)=0, w(3)=1,
 *            w(m)=0 w(m-1-floor((m-1)/3)) if 3 does not divide m, w(m)=1
 *            w(m/3-1) if 3 divides m. The position of a word comes from
 *            pos(empty)=0, pos(0u)=s(pos(u)+1), pos(1u)=3*(pos(u)+1), where
 *            s(k)=k+floor((k-1)/2) (A001651). The OEIS terms were fo...
 * Range:     u8 n <= 10, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A342787_LIMIT 1000u

static uint64_t A342787_child(uint64_t m)
{
    uint64_t a = m - 1;
    uint64_t tp = a / 3;
    return (m % 3 == 0) ? tp : (a - tp);
}

/* Position of the binary complement of word m. Returns 0 if it is past LIMIT. */
static uint64_t A342787_comp_pos(uint64_t m)
{
    unsigned char bits[128];
    int len = 0;
    while (m > 0 && len < 128) {
        bits[len++] = (unsigned char)((m % 3 == 0) ? 1 : 0);
        m = A342787_child(m);
    }
    uint64_t j = 0;
    for (int k = len - 1; k >= 0; --k) {
        if (bits[k] == 0) {
            j = (j + 1) * 3;              /* prepend 1 */
        } else {
            uint64_t i = j + 1;           /* prepend 0 */
            j = i + (i - 1) / 2;
        }
        if (j > A342787_LIMIT) return 0;
    }
    return j;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    for (;;) {
        ++m;
        uint64_t c = A342787_comp_pos(m);
        if (c != 0) {
            ++count;
            if (count == (uint64_t)n)
                return (seq_t)c;
        }
    }
}
