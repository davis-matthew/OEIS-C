/*
 * A387079  Least prime factor of A386482(n).
 * https://oeis.org/A387079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A020639(A386482(n)); A386482 is built by a greedy search
 *            over unused numbers, then its least prime factor is taken
 *            (a(n)=1 when A386482(n)=1)
 * Range:     u8 n <= 196, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A386482_seq = NULL;
static size_t A386482_seq_cap = 0;
static size_t A386482_seq_len = 0;

static uint8_t *A386482_used = NULL;
static size_t A386482_used_cap = 0;

static void A386482_ensure_seq_cap(size_t need)
{
    if (need <= A386482_seq_cap) return;
    size_t new_cap = A386482_seq_cap ? A386482_seq_cap : 16;
    while (new_cap < need) new_cap <<= 1;
    seq_t *tmp = mem_resize(seq_t, A386482_seq, new_cap);
    if (!tmp) abort();
    A386482_seq = tmp;
    A386482_seq_cap = new_cap;
}

static void A386482_ensure_used_cap(size_t need)
{
    if (need <= A386482_used_cap) return;
    size_t new_cap = A386482_used_cap ? A386482_used_cap : 16;
    while (new_cap <= need) new_cap <<= 1;
    uint8_t *tmp = (uint8_t *)realloc(A386482_used, new_cap * sizeof(uint8_t));
    if (!tmp) abort();
    if (new_cap > A386482_used_cap)
        memset(tmp + A386482_used_cap, 0, new_cap - A386482_used_cap);
    A386482_used = tmp;
    A386482_used_cap = new_cap;
}

static seq_t A386482_a(idx_t n)
{
    if (n == 0) return 0;

    if (!A386482_seq) {
        A386482_ensure_seq_cap(2);
        A386482_seq[0] = (seq_t)1;
        A386482_seq[1] = (seq_t)2;
        A386482_seq_len = 2;
        A386482_ensure_used_cap(2);
        A386482_used[1] = 1;
        A386482_used[2] = 1;
    }

    if ((size_t)n <= A386482_seq_len)
        return A386482_seq[(size_t)n - 1];

    while (A386482_seq_len < (size_t)n) {
        seq_t prev = A386482_seq[A386482_seq_len - 1];
        seq_t cand = (seq_t)0;
        bool found = false;

        if (prev > (seq_t)1) {
            for (seq_t down = prev - 1; down >= (seq_t)1; --down) {
                size_t idx = (size_t)down;
                A386482_ensure_used_cap(idx);
                if (!A386482_used[idx] && gcd(prev, down) != (seq_t)1) {
                    cand = down;
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            for (seq_t up = prev + 1;; ++up) {
                size_t idx = (size_t)up;
                A386482_ensure_used_cap(idx);
                if (!A386482_used[idx] && gcd(prev, up) != (seq_t)1) {
                    cand = up;
                    break;
                }
            }
        }

        A386482_ensure_seq_cap(A386482_seq_len + 1);
        A386482_seq[A386482_seq_len++] = cand;
        size_t uidx = (size_t)cand;
        A386482_ensure_used_cap(uidx);
        A386482_used[uidx] = 1;
    }

    return A386482_seq[(size_t)n - 1];
}

static seq_t A020639_lpf(seq_t v)
{
    if (v <= 1) return (seq_t)1;
    if (v % 2 == 0) return (seq_t)2;
    for (seq_t i = 3; i <= v / i; i += 2)
        if (v % i == 0) return i;
    return v;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    return A020639_lpf(A386482_a(n));
}
