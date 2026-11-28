/*
 * A362131  a(n) = smallest missing number u in A360179(1..n).
 * https://oeis.org/A362131
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest positive integer not among A360179(1..n);
 *            A360179 simulated with a hash set and a min-heap, then a running
 *            mex
 * Range:     u8 n <= 2, u16 n <= 32768, u32 n <= 40000, u64 n <= 40000,
 *            u128 n <= 40000, big any n
 * Validated: full, pass, 40000 terms through n = 40000 (2026-11-26)
 * Helpers:   mem, num_divisors_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/num_divisors_seq.h"

static void A362131_push(seq_t *h, size_t *hn, seq_t v)
{
    size_t i = (*hn)++;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (h[p] <= v) break;
        h[i] = h[p];
        i = p;
    }
    h[i] = v;
}

static seq_t A362131_pop(seq_t *h, size_t *hn)
{
    seq_t top = h[0];
    seq_t v = h[--(*hn)];
    size_t n = *hn, i = 0;
    while (1) {
        size_t c = 2 * i + 1;
        if (c >= n) break;
        if (c + 1 < n && h[c + 1] < h[c]) c++;
        if (h[c] >= v) break;
        h[i] = h[c];
        i = c;
    }
    if (n > 0) h[i] = v;
    return top;
}

static size_t A362131_slot(unsigned long long key, unsigned bits)
{
    return (size_t)((key * 0x9E3779B97F4A7C15ULL) >> (64 - bits));
}

static void A362131_hadd(unsigned long long *tab, unsigned bits, unsigned long long key)
{
    size_t mask = ((size_t)1 << bits) - 1;
    size_t s = A362131_slot(key, bits);
    while (tab[s] != 0) {
        if (tab[s] == key) return;
        s = (s + 1) & mask;
    }
    tab[s] = key;
}

static bool A362131_hhas(const unsigned long long *tab, unsigned bits, unsigned long long key)
{
    size_t mask = ((size_t)1 << bits) - 1;
    size_t s = A362131_slot(key, bits);
    while (tab[s] != 0) {
        if (tab[s] == key) return true;
        s = (s + 1) & mask;
    }
    return false;
}

seq_t a(idx_t n)
{
    static seq_t *res = NULL;
    static size_t have = 0;

    if ((size_t)n > have) {
        size_t m = (size_t)n;
        if (m < have * 2) m = have * 2;
        if (m < 1024) m = 1024;

        if (res) mem_free(res);
        res = mem_new(seq_t, m + 2);

        seq_t *seq = mem_new(seq_t, m + 2);
        seq_t *heap = mem_new(seq_t, m + 2);
        size_t hn = 0;
        unsigned bits = 4;
        while (((size_t)1 << bits) < 4 * (m + 2)) bits++;
        unsigned long long *tab =
            (unsigned long long *)calloc((size_t)1 << bits, sizeof(unsigned long long));
        bool *seen = (bool *)calloc(m + 4, sizeof(bool));

        seq_t cur = 1;
        for (size_t i = 1; i <= m; i++) {
            seq_t val;
            if (i == 1) {
                val = 1;
            } else {
                if (i >= 3) {
                    seq_t t = seq[i - 2];
                    A362131_hadd(tab, bits, (unsigned long long)t);
                    A362131_push(heap, &hn, t);
                }
                seq_t prev = seq[i - 1];
                if (!A362131_hhas(tab, bits, (unsigned long long)prev)) {
                    val = num_divisors_seq(prev);
                } else {
                    seq_t u = A362131_pop(heap, &hn);
                    val = prev + num_divisors_seq(u);
                }
            }
            seq[i] = val;
            if (val <= (seq_t)(m + 1)) seen[(size_t)val] = true;
            while (cur <= (seq_t)(m + 1) && seen[(size_t)cur]) cur++;
            res[i] = cur;
        }

        mem_free(seq);
        mem_free(heap);
        free(tab);
        free(seen);
        have = m;
    }
    return res[n];
}
