/*
 * A393101  Number of character comparisons needed by Knuth-Morris-Pratt
 *          string search to identify the first occurrence of string n in the
 *          infinite Champernowne word 123456789101112... (A033307).
 * https://oeis.org/A393101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   comparisons made by KMP with the optimised failure table
 *            (Knuth's next[]), counted until the first match of str(n) in
 *            123456789101112...
 * Range:     u8 n <= 117, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdio.h>
#include <stdint.h>

/* Knuth-Morris-Pratt with the optimised failure table (Knuth's "next"):
   after a mismatch at pattern position q the search falls back to next[q],
   where next skips every fallback whose pattern character equals pat[q] (it
   would fail the same way); next[q] = -1 means advance the text. Each text
   character is compared until it matches or the fallback reaches -1, and
   every comparison is counted. This variant reproduces all b-file terms; the
   old code stopped at the first skipped fallback instead of following the
   chain (a(999) = 189 instead of 2590). */
seq_t a(idx_t n)
{
    char pat[32], buf[32];
    int len = snprintf(pat, sizeof pat, "%llu", (unsigned long long)n);
    int f[32], nxt[32], q, k;
    seq_t comparisons = 0;
    uint64_t num;

    /* ordinary failure function f[i] = longest proper border of pat[0..i] */
    f[0] = 0;
    for (q = 1, k = 0; q < len; q++) {
        while (k > 0 && pat[q] != pat[k]) k = f[k - 1];
        if (pat[q] == pat[k]) k++;
        f[q] = k;
    }
    nxt[0] = -1;
    for (q = 1; q < len; q++) {
        nxt[q] = f[q - 1];
        if (pat[nxt[q]] == pat[q]) nxt[q] = nxt[nxt[q]];
    }

    q = 0;
    for (num = 1;; num++) {
        int slen = snprintf(buf, sizeof buf, "%llu", (unsigned long long)num), pos;
        for (pos = 0; pos < slen; pos++) {
            char c = buf[pos];
            for (;;) {
                comparisons++;
                if (c == pat[q]) {
                    if (++q == len) return comparisons;
                    break;
                }
                q = nxt[q];
                if (q < 0) { q = 0; break; }
            }
        }
    }
}
