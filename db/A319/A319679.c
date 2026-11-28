/*
 * A319679  Number of distinct prime signatures that occur when map x ->
 *          A268674(x) is iterated, starting from x = n, until an even number
 *          is reached; a(1) = 0 by convention.
 * https://oeis.org/A319679
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct prime signatures (A046523) among the
 *            values n, A268674(n), A268674(A268674(n)), ... up to and
 *            including the first even term; a(1) = 0. Computed by direct
 *            iteration and trial-division factoring
 * Range:     u8 n <= 32769, u16 n <= 32769, u32 n <= 32769, u64 n <= 32769,
 *            u128 n <= 32769, big any n
 * Validated: full, pass, 32769 terms through n = 32769 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static bool A268674_ok(idx_t x, idx_t bound)
{
    for (idx_t d = 2; d < bound && d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static bool A268674_isprime(idx_t x)
{
    if (x < 2) return false;
    for (idx_t d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static idx_t A268674_step(idx_t n)
{
    while (n > 1 && (n & 1) == 0) n >>= 1;
    if (n <= 1) return 1;

    idx_t p = n;
    for (idx_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) { p = d; break; }
    idx_t t = n / p;

    idx_t c = 0;
    for (idx_t u = 1; u <= t; ++u)
        if (A268674_ok(u, p)) ++c;

    idx_t q = p - 1;
    while (!A268674_isprime(q)) --q;

    idx_t cnt = 0, s = 0;
    while (cnt < c) {
        ++s;
        if (A268674_ok(s, q)) ++cnt;
    }
    return q * s;
}

typedef struct { unsigned char e[16]; } A319679_sig;

static void A319679_signature(idx_t x, A319679_sig *out)
{
    memset(out->e, 0, sizeof(out->e));
    int k = 0;
    for (idx_t d = 2; d * d <= x; ++d) {
        if (x % d == 0) {
            int c = 0;
            while (x % d == 0) { x /= d; ++c; }
            if (k < 16) out->e[k++] = (unsigned char)c;
        }
    }
    if (x > 1 && k < 16) out->e[k++] = 1;
    /* sort descending (insertion sort) */
    for (int i = 1; i < k; ++i) {
        unsigned char v = out->e[i];
        int j = i - 1;
        while (j >= 0 && out->e[j] < v) { out->e[j + 1] = out->e[j]; --j; }
        out->e[j + 1] = v;
    }
}

seq_t a(idx_t n)
{
    if (n <= 1) return 0;
    A319679_sig seen[256];
    int cnt = 0;
    idx_t x = n;
    for (;;) {
        A319679_sig s;
        A319679_signature(x, &s);
        bool found = false;
        for (int i = 0; i < cnt; ++i)
            if (memcmp(seen[i].e, s.e, sizeof(s.e)) == 0) { found = true; break; }
        if (!found && cnt < 256) seen[cnt++] = s;
        if ((x & 1) == 0) break;
        x = A268674_step(x);
    }
    return (seq_t)cnt;
}
