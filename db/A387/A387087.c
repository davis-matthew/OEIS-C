/*
 * A387087  GCD of pairs of consecutive terms of the sequence A386482.
 * https://oeis.org/A387087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A386482(n), A386482(n+1)); A386482 is built by a
 *            greedy search with memoisation
 * Range:     u8 n <= 195, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-20)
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

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t x = A386482_a(n);
    seq_t y = A386482_a(n + 1);
    return gcd(x, y);
}
