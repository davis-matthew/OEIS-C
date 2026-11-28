/*
 * A380118  a(n) = Sum_{k=1..n} (A014963(k) - A061397(k)).
 * https://oeis.org/A380118
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} t(k), t(1)=1, t(k)=0 if k prime, t(k)=p if
 *            k=p^e (e>=2), else 1 (i.e. A014963(k) - A061397(k))
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A380118_cache = NULL;
static idx_t A380118_len = 0;
static idx_t A380118_cap = 0;

static seq_t A380118_term(idx_t k)
{
    if (k <= 1)
        return (seq_t)1;
    idx_t spf = 0;
    for (idx_t i = 2; i <= k / i; ++i) {
        if (k % i == 0) {
            spf = i;
            break;
        }
    }
    if (spf == 0)
        return (seq_t)0;          /* prime: p - p */
    idx_t t = k;
    while (t % spf == 0)
        t /= spf;
    if (t == 1)
        return (seq_t)spf;        /* proper prime power: p - 0 */
    return (seq_t)1;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (n >= A380118_cap) {
        idx_t new_cap = A380118_cap ? A380118_cap * 2 : 16;
        if (new_cap < n + 1)
            new_cap = n + 1;
        seq_t *p = mem_resize(seq_t, A380118_cache, new_cap);
        if (!p)
            exit(1);
        A380118_cache = p;
        A380118_cap = new_cap;
    }
    if (n <= A380118_len)
        return A380118_cache[n];
    seq_t sum = A380118_len ? A380118_cache[A380118_len] : (seq_t)0;
    for (idx_t k = A380118_len + 1; k <= n; ++k) {
        sum += A380118_term(k);
        A380118_cache[k] = sum;
    }
    A380118_len = n;
    return A380118_cache[n];
}
