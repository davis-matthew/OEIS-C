/*
 * A122154  Inverse permutation to A076105.
 * https://oeis.org/A122154
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A076105(k) = n (inverse permutation);
 *            computed by generating A076105 row by row and recording
 *            positions
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "../utils/mem.h"

static idx_t *ip_pos = NULL;      /* ip_pos[v] = position of value v (0 if not yet placed) */
static idx_t ip_cap = 0;
static idx_t ip_len = 0;          /* terms generated so far */
static idx_t ip_next = 1;         /* smallest possibly-unused number */
static idx_t ip_row = 0;          /* rows completed */
static seq_t ip_prev = 0;         /* sum of previous row */

static void ip_ensure(idx_t need)
{
    if (need <= ip_cap) return;
    idx_t nc = ip_cap ? ip_cap : 64;
    while (nc < need) nc <<= 1;
    idx_t *t = (idx_t *)realloc(ip_pos, (size_t)(nc + 1) * sizeof(idx_t));
    if (!t) abort();
    memset(t + ip_cap + 1, 0, (size_t)(nc - ip_cap) * sizeof(idx_t));
    ip_pos = t;
    ip_cap = nc;
}

static void ip_gen_row(void)
{
    if (ip_row == 0) {
        ip_ensure(1);
        ip_pos[1] = ++ip_len;
        ip_prev = 1;
        ip_next = 2;
        ip_row = 1;
        return;
    }
    idx_t len = ip_row + 1;
    seq_t sum = 0;
    for (idx_t i = 0; i + 1 < len; ++i) {
        ip_ensure(ip_next);
        while (ip_next <= ip_cap && ip_pos[ip_next]) ++ip_next;
        ip_ensure(ip_next);
        ip_pos[ip_next] = ++ip_len;
        sum += (seq_t)ip_next;
        ++ip_next;
    }
    seq_t rem = sum % ip_prev;
    seq_t cand = (ip_prev - rem) % ip_prev;
    if (cand == 0) cand = ip_prev;
    for (;;) {
        idx_t ci = (idx_t)cand;
        ip_ensure(ci);
        if (!ip_pos[ci]) break;
        cand += ip_prev;
    }
    ip_pos[(idx_t)cand] = ++ip_len;
    ip_prev = sum + cand;
    ip_row = len;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    for (;;) {
        if (n <= ip_cap && ip_pos[n]) return (seq_t)ip_pos[n];
        ip_ensure(n);
        ip_gen_row();
    }
}
