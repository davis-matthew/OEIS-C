/*
 * A053393  Periodic points under the map A053392 that adds consecutive pairs
 *          of digits and concatenates them.
 * https://oeis.org/A053393
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, nice, more
 * Formula:   a(n) = n-th (0-indexed) number m in increasing order that is
 *            periodic under A053392, i.e. A053392^k(m) = m for some k >= 1;
 *            found by a search that iterates A053392 on digit strings
 * Range:     u8 n <= 0, u16 n <= 30, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define A053393_MAXLEN 48
#define A053393_STEPS 12
#define A053393_CAP 200000

static bool A053393_periodic(uint64_t m)
{
    int n0[24];
    int l0 = 0;
    int tmp[24];
    uint64_t t = m;
    if (t == 0) {
        return true; /* f(0) = 0 */
    }
    while (t > 0) {
        tmp[l0++] = (int)(t % 10);
        t /= 10;
    }
    for (int i = 0; i < l0; i++) {
        n0[i] = tmp[l0 - 1 - i];
    }
    int cur[A053393_MAXLEN], nxt[A053393_MAXLEN];
    int lc = l0;
    for (int i = 0; i < l0; i++) {
        cur[i] = n0[i];
    }
    for (int step = 0; step < A053393_STEPS; step++) {
        int ln = 0;
        if (lc < 2) {
            nxt[ln++] = 0;
        } else {
            for (int i = 0; i + 1 < lc; i++) {
                int s = cur[i] + cur[i + 1];
                if (ln + 2 > A053393_MAXLEN) {
                    return false;
                }
                if (s >= 10) {
                    nxt[ln++] = 1;
                    nxt[ln++] = s - 10;
                } else {
                    nxt[ln++] = s;
                }
            }
        }
        /* strip leading zeros (keep at least one digit) */
        int st = 0;
        while (st < ln - 1 && nxt[st] == 0) {
            st++;
        }
        lc = ln - st;
        for (int i = 0; i < lc; i++) {
            cur[i] = nxt[st + i];
        }
        if (lc == l0) {
            bool eq = true;
            for (int i = 0; i < lc; i++) {
                if (cur[i] != n0[i]) {
                    eq = false;
                    break;
                }
            }
            if (eq) {
                return true;
            }
        }
        if (lc == 1 && cur[0] == 0) {
            return false;
        }
    }
    return false;
}

seq_t a(idx_t n)
{
    static uint64_t found[A053393_CAP];
    static size_t cnt = 0;
    static uint64_t next = 0;
    while (cnt <= (size_t)n && cnt < A053393_CAP && next != UINT64_MAX) {
        if (A053393_periodic(next)) {
            found[cnt++] = next;
        }
        next++;
    }
    if ((size_t)n < cnt) {
        return (seq_t)found[n];
    }
    return 0;
}
