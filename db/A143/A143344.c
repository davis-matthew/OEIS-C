/*
 * A143344  First differences of A022941.
 * https://oeis.org/A143344
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A022941(n+1) - A022941(n), where A022941: b(1)=1, b(2)=2,
 *            b(n)=b(n-1)+c(n-2) for n>=3, c = complement of b
 * Range:     u8 n <= 230, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A022941_a(idx_t n) {
    static seq_t *a_arr = NULL;
    static seq_t *c_arr = NULL;
    static size_t a_cap = 0, c_cap = 0;
    static size_t a_len = 0, c_len = 0;
    static seq_t next_candidate = 1;
    static size_t comp_a_index = 0;

    if (n == 0) return 0;

    while (a_len < (size_t)n) {
        while (a_len >= 2 && c_len < a_len - 1) {
            seq_t x = next_candidate;
            while (1) {
                while (comp_a_index < a_len && a_arr[comp_a_index] < x)
                    ++comp_a_index;
                if (comp_a_index < a_len && a_arr[comp_a_index] == x) {
                    ++x;
                    continue;
                }
                if (c_len >= c_cap) {
                    size_t new_cap = c_cap ? c_cap << 1U : 8U;
                    seq_t *tmp = mem_resize(seq_t, c_arr, new_cap);
                    if (!tmp) exit(1);
                    c_arr = tmp;
                    c_cap = new_cap;
                }
                c_arr[c_len++] = x;
                next_candidate = x + 1;
                break;
            }
        }

        seq_t new_val;
        if (a_len == 0) {
            new_val = 1;
        } else if (a_len == 1) {
            new_val = 2;
        } else {
            new_val = a_arr[a_len - 1] + c_arr[a_len - 2];
        }

        if (a_len >= a_cap) {
            size_t new_cap = a_cap ? a_cap << 1U : 8U;
            seq_t *tmp = mem_resize(seq_t, a_arr, new_cap);
            if (!tmp) exit(1);
            a_arr = tmp;
            a_cap = new_cap;
        }
        a_arr[a_len++] = new_val;
    }

    return a_arr[n - 1];
}

seq_t a(idx_t n) {
    return A022941_a(n + 1) - A022941_a(n);
}
