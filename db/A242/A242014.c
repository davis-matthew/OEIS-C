/*
 * A242014  Where record values occur in A005210.
 * https://oeis.org/A242014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   positions k where A005210(k) > A005210(j) for all j<k;
 *            A005210(n) = |A005210(n-1) + 2*A005210(n-2) - n|,
 *            A005210(1)=A005210(2)=1. Computed by direct scan, recording
 *            strict records
 * Range:     u8 n <= 14, u16 n <= 136, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *rec_pos = NULL;
static idx_t rec_cnt = 0;
static idx_t rec_cap = 0;
static idx_t scan_k = 0;
static seq_t scan_x, scan_y, scan_max;

static void rec_push(idx_t k) {
    if (rec_cnt >= rec_cap) {
        idx_t nc = rec_cap ? rec_cap * 2 : 64;
        if (rec_pos == NULL) rec_pos = mem_new(seq_t, nc);
        else rec_pos = mem_resize(seq_t, rec_pos, nc);
        rec_cap = nc;
    }
    rec_pos[rec_cnt++] = (seq_t)k;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (scan_k == 0) {
        scan_k = 2;
        scan_x = 1;
        scan_y = 1;
        scan_max = 1;
        rec_push(1);
    }
    while (rec_cnt < n) {
        scan_k++;
        seq_t kk = (seq_t)scan_k;
        seq_t s = scan_y + 2 * scan_x;
        seq_t z = (s >= kk) ? (s - kk) : (kk - s);
        scan_x = scan_y;
        scan_y = z;
        if (z > scan_max) {
            scan_max = z;
            rec_push(scan_k);
        }
    }
    return rec_pos[n - 1];
}
