/*
 * A304750  Restricted growth sequence transform of A292240(n), formed from
 *          0-digits in ternary representation of A254103(n).
 * https://oeis.org/A304750
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform (labels 1,2,3,... by first
 *            occurrence) of A292240(n), where A292240(n) =
 *            A291770(A254103(n)); A254103(0)=0, A254103(2n)=3*A254103(n)-1,
 *            A254103(2n+1)=floor(3*(1+A254103(n))/2); A291770(m) = binary
 *            number marking non-leading 0 digits of m in base 3
 * Range:     u8 n <= 63, u16 n <= 2047, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A304750_bits(seq_t x)
{
    seq_t result = 0;
    unsigned pos = 0;
    const unsigned bitlen = (unsigned)sizeof(seq_t) * 8;
    while (x > 0) {
        if (x % 3 == 0) {
            if (pos < bitlen) result |= ((seq_t)1 << pos);
        }
        x /= 3;
        pos++;
    }
    return result;
}

seq_t a(idx_t n)
{
    static seq_t *t = NULL;      /* A254103 values */
    static seq_t *keys = NULL;   /* sorted distinct A292240 values */
    static idx_t *keylab = NULL; /* label of each key */
    static idx_t *lab = NULL;    /* label for each index */
    static size_t cap = 0;
    static size_t done = 0;
    static size_t m = 0;

    if ((size_t)n >= cap) {
        size_t newcap = cap ? cap << 1 : 16;
        while (newcap <= (size_t)n) newcap <<= 1;
        t = mem_resize(seq_t, t, newcap);
        keys = mem_resize(seq_t, keys, newcap);
        keylab = (idx_t *)realloc(keylab, newcap * sizeof(idx_t));
        lab = (idx_t *)realloc(lab, newcap * sizeof(idx_t));
        if (!t || !keys || !keylab || !lab) abort();
        cap = newcap;
    }

    while (done <= (size_t)n) {
        size_t k = done;
        if (k == 0) t[k] = (seq_t)0;
        else if ((k & 1) == 0) t[k] = (seq_t)3 * t[k >> 1] - (seq_t)1;
        else t[k] = ((seq_t)3 * (t[k >> 1] + (seq_t)1)) / (seq_t)2;

        seq_t key = A304750_bits(t[k]);
        size_t lo = 0, hi = m;
        while (lo < hi) {
            size_t mid = lo + (hi - lo) / 2;
            if (keys[mid] < key) lo = mid + 1;
            else hi = mid;
        }
        if (lo < m && keys[lo] == key) {
            lab[k] = keylab[lo];
        } else {
            for (size_t j = m; j > lo; --j) {
                keys[j] = keys[j - 1];
                keylab[j] = keylab[j - 1];
            }
            keys[lo] = key;
            keylab[lo] = (idx_t)(m + 1);
            lab[k] = (idx_t)(m + 1);
            m++;
        }
        done++;
    }
    return (seq_t)lab[n];
}
