/*
 * A158813  Largest prime factor of entries in A158725(n).
 * https://oeis.org/A158813
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A006530(A158725(n)); A158725 is found by a memoised
 *            search over integers, and the largest prime factor is found by
 *            trial division
 * Range:     u8 n <= 10, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A158813_lpf(seq_t x)
{
    seq_t largest = 1;
    seq_t p = 2;
    while (p <= x / p) {
        if (x % p == 0) {
            largest = p;
            while (x % p == 0) x /= p;
        }
        p += (p == 2) ? 1 : 2;
    }
    if (x > 1) largest = x;
    return largest;
}

static bool A158813_ok_alt(seq_t x)
{
    seq_t so = 0, se = 0, t = x;
    int pos = 1;
    while (t > 0) {
        seq_t d = t % 10;
        if (pos & 1) so += d; else se += d;
        t /= 10;
        pos++;
    }
    seq_t diff = so >= se ? so - se : se - so;
    return (diff % 11) != 0;
}

static bool A158813_ok_root(seq_t x)
{
    seq_t s = 0, t = x;
    while (t > 0) { s += t % 10; t /= 10; }
    return (s % 3) != 0;
}

static bool A158813_repdigit(seq_t x)
{
    seq_t first = x % 10;
    seq_t t = x / 10;
    while (t > 0) {
        if (t % 10 != first) return false;
        t /= 10;
    }
    return true;
}

static size_t A158813_len = 0;
static size_t A158813_cap = 0;
static seq_t *A158813_cache = NULL;
static idx_t A158813_last = 0;

static void A158813_append(seq_t val)
{
    if (A158813_len == 0) {
        A158813_cap = 16;
        A158813_cache = mem_new(seq_t, A158813_cap);
    } else if (A158813_len == A158813_cap) {
        A158813_cap <<= 1;
        A158813_cache = mem_resize(seq_t, A158813_cache, A158813_cap);
    }
    A158813_cache[A158813_len++] = val;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A158813_len < n) {
        A158813_last++;
        seq_t c = (seq_t)A158813_last;
        seq_t d = c % 10;
        if (!(d == 1 || d == 3 || d == 7 || d == 9)) continue;
        if (c % 3 == 0 || c % 5 == 0 || c % 11 == 0) continue;
        if (A158813_repdigit(c)) continue;
        if (!A158813_ok_root(c)) continue;
        if (!A158813_ok_alt(c)) continue;
        seq_t l = A158813_lpf(c);
        if (l == c) continue; /* prime */
        A158813_append(l);
    }
    return A158813_cache[n - 1];
}
