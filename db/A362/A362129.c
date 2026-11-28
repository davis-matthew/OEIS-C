/*
 * A362129  a(n) = A360179(n) mod 2.
 * https://oeis.org/A362129
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A360179(n) mod 2, where A360179(1) = 1; if A360179(n-1)
 *            is novel, A360179(n) = d(A360179(n-1)), else A360179(n) =
 *            A360179(n-1) + d(u), with u the smallest unstarred prior term
 *            (then starred). Computed by direct simulation
 * Range:     u8 n <= 5283, u16 n <= 40000, u32 n <= 40000, u64 n <= 40000,
 *            u128 n <= 40000, big any n
 * Validated: full, pass, 40000 terms through n = 40000 (2026-11-26)
 * Helpers:   mem, num_divisors_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/num_divisors_seq.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *seq = NULL;
    static bool *starred = NULL;
    static size_t cap = 0;
    static idx_t len = 0;

    if ((size_t)n + 1 > cap) {
        size_t newcap = (cap == 0) ? 64 : cap * 2;
        if (newcap < (size_t)n + 1) newcap = (size_t)n + 1;
        seq_t *ns = mem_new(seq_t, newcap);
        bool *nst = (bool *)calloc(newcap, sizeof(bool));
        for (idx_t i = 1; i <= len; ++i) {
            ns[i] = seq[i];
            nst[i] = starred[i];
        }
        if (seq) mem_free(seq);
        if (starred) free(starred);
        seq = ns;
        starred = nst;
        cap = newcap;
    }

    if (len == 0) {
        seq[1] = (seq_t)1;
        starred[1] = false;
        len = 1;
    }

    for (idx_t i = len + 1; i <= n; ++i) {
        seq_t prev = seq[i - 1];
        bool novel = true;
        for (idx_t j = 1; j < i - 1; ++j) {
            if (seq[j] == prev) { novel = false; break; }
        }
        if (novel) {
            seq[i] = num_divisors_seq(prev);
        } else {
            seq_t best_val = 0;
            idx_t best_idx = 0;
            bool found = false;
            for (idx_t j = 1; j < i - 1; ++j) {
                if (!starred[j]) {
                    if (!found || seq[j] < best_val) {
                        best_val = seq[j];
                        best_idx = j;
                        found = true;
                    }
                }
            }
            starred[best_idx] = true;
            seq[i] = prev + num_divisors_seq(best_val);
        }
        starred[i] = false;
        len = i;
    }

    return (seq_t)(seq[n] % 2);
}
