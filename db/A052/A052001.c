/*
 * A052001  Even partition numbers.
 * https://oeis.org/A052001
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th even value among the partition numbers A000041, i.e.
 *            a(n) = 2*A213179(n); computed by iterating p(k) via Euler's
 *            pentagonal recurrence (p(0) = 1) and collecting the even values
 *            in order
 * Range:     u8 n <= 6, u16 n <= 18, u32 n <= 58, u64 n <= 190, u128 n <= 705,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *ev_p = NULL;
static size_t ev_p_cap = 0, ev_p_len = 0;
static seq_t *ev_list = NULL;
static size_t ev_cap = 0, ev_len = 0;

static seq_t *ev_grow(seq_t *old, size_t len, size_t newcap)
{
    seq_t *m = mem_new(seq_t, newcap);
    size_t i;
    for (i = 0; i < len; i++) m[i] = old[i];
    if (old) mem_free(old);
    return m;
}

seq_t a(idx_t n)
{
    size_t need = (size_t)n;
    if (need > ev_cap) {
        size_t cap = ev_cap ? ev_cap : 64;
        while (cap < need) cap *= 2;
        ev_list = ev_grow(ev_list, ev_len, cap);
        ev_cap = cap;
    }
    while (ev_len < need) {
        size_t m = ev_p_len;
        if (m + 1 > ev_p_cap) {
            size_t cap = ev_p_cap ? ev_p_cap * 2 : 256;
            ev_p = ev_grow(ev_p, ev_p_len, cap);
            ev_p_cap = cap;
        }
        seq_t pos = 0, neg = 0;
        if (m == 0) {
            pos = 1;
        } else {
            size_t k;
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > m) break;
                if (k & 1) {
                    pos += ev_p[m - g1];
                    if (g2 <= m) pos += ev_p[m - g2];
                } else {
                    neg += ev_p[m - g1];
                    if (g2 <= m) neg += ev_p[m - g2];
                }
            }
        }
        seq_t v = pos - neg;
        ev_p[m] = v;
        ev_p_len++;
        if (m >= 2 && v % 2 == 0) {
            ev_list[ev_len++] = v;
        }
    }
    return ev_list[need - 1];
}
