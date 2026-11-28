/*
 * A304740  Restricted growth sequence transform of A304760(n), formed from
 *          1-digits in ternary representation of A254103(n).
 * https://oeis.org/A304740
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = RGS transform of A304760: label each value by order of
 *            first appearance (1,2,3,...), where A304760(n) =
 *            A289813(A254103(n)); A254103(0)=0, A254103(2n)=3*A254103(n)-1,
 *            A254103(2n+1)=floor(3*(1+A254103(n))/2); A289813(0)=0,
 *            A289813(3n)=2*A289813(n), A289813(3n+1)=2*A289813(n)+1,
 *            A289813(3n+2...
 * Range:     u8 n <= 79, u16 n <= 2559, u32 n <= 65537, u64 n <= 65537,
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

static seq_t A304740_A254103(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t r = A304740_A254103(n >> 1);
    if ((n & 1) == 0)
        return (seq_t)3 * r - (seq_t)1;
    return ((seq_t)3 * ((seq_t)1 + r)) / (seq_t)2;
}

static seq_t A304740_A289813(seq_t x)
{
    if (x == 0) return (seq_t)0;
    seq_t r = A304740_A289813(x / 3);
    if (x % 3 == 1)
        return (r << 1) | 1;
    return r << 1;
}

seq_t a(idx_t n)
{
    static seq_t *res = NULL;    /* computed terms */
    static seq_t *keys = NULL;   /* sorted distinct values */
    static seq_t *labs = NULL;   /* their labels */
    static size_t cap = 0;
    static size_t done = 0;      /* terms computed */
    static size_t d = 0;         /* distinct count */

    size_t need = (size_t)n + 1;
    if (need > cap) {
        size_t newcap = cap ? cap : 16;
        while (newcap < need) newcap <<= 1;
        res = mem_resize(seq_t, res, newcap);
        keys = mem_resize(seq_t, keys, newcap);
        labs = mem_resize(seq_t, labs, newcap);
        cap = newcap;
    }

    while (done < need) {
        seq_t v = A304740_A289813(A304740_A254103((idx_t)done));
        size_t lo = 0, hi = d;
        while (lo < hi) {
            size_t mid = (lo + hi) / 2;
            if (keys[mid] < v) lo = mid + 1;
            else hi = mid;
        }
        if (lo < d && keys[lo] == v) {
            res[done] = labs[lo];
        } else {
            for (size_t i = d; i > lo; --i) {
                keys[i] = keys[i - 1];
                labs[i] = labs[i - 1];
            }
            seq_t lab = (seq_t)(d + 1);
            keys[lo] = v;
            labs[lo] = lab;
            d++;
            res[done] = lab;
        }
        done++;
    }
    return res[n];
}
