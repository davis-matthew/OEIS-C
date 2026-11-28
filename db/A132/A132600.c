/*
 * A132600  Where record values occur in A132597.
 * https://oeis.org/A132600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m of the n-th strict record high of A132597 (found
 *            by scanning A132597(m), m = 1, 2, ...)
 * Range:     u8 n <= 22, u16 n <= 598, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void A132600_to_ternary(seq_t val, char *out, size_t *len)
{
    if (val == (seq_t)0) {
        out[0] = '0';
        *len = 1;
        return;
    }
    seq_t x = val;
    char tmp[128];
    size_t pos = 0;
    while (x != (seq_t)0) {
        seq_t d = x % (seq_t)3;
        tmp[pos++] = '0' + (unsigned)d;
        x /= (seq_t)3;
    }
    *len = pos;
    for (size_t i = 0; i < pos; ++i)
        out[i] = tmp[pos - 1 - i];
}

static seq_t A132597_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    static seq_t *values  = NULL;
    static size_t val_cap = 0;
    static idx_t  lastComputed = 0;

    static char *S          = NULL;
    static size_t S_len     = 0;
    static size_t S_cap     = 0;
    static idx_t next_extend = 1;

    if (!values) {
        val_cap = 16;
        values = mem_new(seq_t, val_cap);
    }
    if ((size_t)n >= val_cap) {
        size_t newcap = val_cap ? val_cap * 2 : 16;
        while (newcap <= (size_t)n) newcap *= 2;
        values = mem_resize(seq_t, values, newcap);
        val_cap = newcap;
    }

    if (n <= lastComputed)
        return values[n];

    for (idx_t k = lastComputed + 1; k <= n; ++k) {
        char pat[128];
        size_t pat_len;
        A132600_to_ternary((seq_t)k, pat, &pat_len);

        size_t pos = (size_t)-1;
        while (true) {
            if (pat_len <= S_len) {
                for (size_t i = 0; i + pat_len <= S_len; ++i) {
                    if (S[i] == pat[0]) {
                        bool ok = true;
                        for (size_t j = 1; j < pat_len; ++j) {
                            if (S[i + j] != pat[j]) {
                                ok = false;
                                break;
                            }
                        }
                        if (ok) {
                            pos = i;
                            break;
                        }
                    }
                }
            }
            if (pos != (size_t)-1)
                break;

            char num[128];
            size_t num_len;
            A132600_to_ternary((seq_t)next_extend, num, &num_len);

            if (S_len + num_len > S_cap) {
                size_t newcap = S_cap ? S_cap * 2 : 16;
                while (newcap < S_len + num_len) newcap <<= 1;
                S = (char*)realloc(S, newcap);
                S_cap = newcap;
            }
            memcpy(S + S_len, num, num_len);
            S_len += num_len;
            ++next_extend;
        }

        seq_t a_val = (seq_t)(pos + 1);
        values[k] = a_val;

        char repl[128];
        size_t repl_len;
        A132600_to_ternary(a_val, repl, &repl_len);

        if (repl_len == pat_len) {
            memcpy(S + pos, repl, repl_len);
        } else {
            long long shift = (long long)repl_len - (long long)pat_len;
            size_t tail_len = S_len - (pos + pat_len);

            if (shift > 0) {
                if (S_len + (size_t)shift > S_cap) {
                    size_t newcap = S_cap ? S_cap * 2 : 16;
                    while (newcap < S_len + (size_t)shift) newcap <<= 1;
                    S = (char*)realloc(S, newcap);
                    S_cap = newcap;
                }
                memmove(S + pos + repl_len, S + pos + pat_len, tail_len);
                S_len += (size_t)shift;
            } else if (shift < 0) {
                memmove(S + pos + repl_len, S + pos + pat_len, tail_len);
                S_len -= (size_t)(-shift);
            }
            memcpy(S + pos, repl, repl_len);
        }
    }

    lastComputed = n;
    return values[n];
}

seq_t a(idx_t n)
{
    static idx_t *recs = NULL;
    static size_t rec_cnt = 0, rec_cap = 0;
    static idx_t scanned = 0;
    static seq_t best = 0;

    if (n == 0)
        return (seq_t)0;

    while (rec_cnt < (size_t)n) {
        ++scanned;
        seq_t v = A132597_a(scanned);
        if (scanned == 1 || v > best) {
            best = v;
            if (rec_cnt >= rec_cap) {
                rec_cap = rec_cap ? rec_cap * 2 : 64;
                recs = (idx_t*)realloc(recs, rec_cap * sizeof(idx_t));
            }
            recs[rec_cnt++] = scanned;
        }
    }
    return (seq_t)recs[(size_t)n - 1];
}
