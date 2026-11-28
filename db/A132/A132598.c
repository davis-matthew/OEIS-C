/*
 * A132598  Smallest m such that A132597(m) = n.
 * https://oeis.org/A132598
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m such that A132597(m) = n; found by simulating
 *            A132597 (ternary string S with first-occurrence replacement) and
 *            recording the first m for each value
 * Range:     u8 n <= 12, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static void A132598_tern(uint64_t v, char *out, size_t *len)
{
    char tmp[80];
    size_t p = 0;
    if (v == 0) { out[0] = '0'; *len = 1; return; }
    while (v) { tmp[p++] = (char)('0' + (int)(v % 3)); v /= 3; }
    *len = p;
    for (size_t i = 0; i < p; ++i) out[i] = tmp[p - 1 - i];
}

seq_t a(idx_t n)
{
    static uint64_t *first = NULL;   /* first[v] = smallest m with A132597(m)=v, 0 = unknown */
    static size_t cap = 0;
    static char *S = NULL;
    static size_t S_len = 0, S_cap = 0;
    static uint64_t next_ext = 1;
    static uint64_t k = 0;
    const uint64_t LIMIT = (uint64_t)1 << 26;

    if (n == 0 || (uint64_t)n > LIMIT) return (seq_t)0;
    if (!first) {
        cap = 1024;
        first = (uint64_t *)calloc(cap, sizeof(uint64_t));
    }
    while (true) {
        if ((size_t)n < cap && first[n] != 0) return (seq_t)first[n];

        ++k;
        char pat[80], repl[80], num[80];
        size_t pl, rl, nl;
        A132598_tern(k, pat, &pl);
        size_t pos = (size_t)-1;
        while (true) {
            if (pl <= S_len) {
                for (size_t i = 0; i + pl <= S_len; ++i) {
                    if (S[i] == pat[0] && memcmp(S + i, pat, pl) == 0) { pos = i; break; }
                }
            }
            if (pos != (size_t)-1) break;
            A132598_tern(next_ext, num, &nl);
            if (S_len + nl + 80 > S_cap) {
                size_t nc = S_cap ? S_cap * 2 : 1024;
                while (nc < S_len + nl + 80) nc <<= 1;
                S = (char *)realloc(S, nc);
                S_cap = nc;
            }
            memcpy(S + S_len, num, nl);
            S_len += nl;
            ++next_ext;
        }
        uint64_t val = (uint64_t)pos + 1;
        if (val <= LIMIT) {
            if ((size_t)val >= cap) {
                size_t nc = cap;
                while (nc <= (size_t)val) nc *= 2;
                first = (uint64_t *)realloc(first, nc * sizeof(uint64_t));
                memset(first + cap, 0, (nc - cap) * sizeof(uint64_t));
                cap = nc;
            }
            if (first[val] == 0) first[val] = k;
        }
        A132598_tern(val, repl, &rl);
        if (rl != pl) {
            size_t tail = S_len - (pos + pl);
            if (rl > pl && S_len + (rl - pl) > S_cap) {
                size_t nc = S_cap * 2;
                while (nc < S_len + (rl - pl)) nc <<= 1;
                S = (char *)realloc(S, nc);
                S_cap = nc;
            }
            memmove(S + pos + rl, S + pos + pl, tail);
            S_len = S_len - pl + rl;
        }
        memcpy(S + pos, repl, rl);
    }
}
