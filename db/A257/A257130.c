/*
 * A257130  Where the difference A055938(n) - A005187(n) obtains record
 *          values; positions of records in A257126.
 * https://oeis.org/A257130
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position m of the n-th strict record of d(m) = A055938(m)
 *            - A005187(m); computed by a streaming scan of the complement of
 *            A005187
 * Range:     u8 n <= 9, u16 n <= 23, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A005187_val(idx_t n)
{
    seq_t result = 0;
    seq_t p = (seq_t)n;
    while (p > 0) {
        result += p;
        p >>= 1;
    }
    return result;
}

static idx_t rec_pos[256];
static idx_t rec_cnt = 0;
static idx_t scan_m = 0;
static seq_t scan_j = 0;
static idx_t scan_k = 0;
static seq_t scan_bk = 0;
static seq_t best_d = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (rec_cnt < n && rec_cnt < 256) {
        /* next integer not in A005187 (next term of A055938) */
        for (;;) {
            ++scan_j;
            while (scan_bk < scan_j) {
                ++scan_k;
                scan_bk = A005187_val(scan_k);
            }
            if (scan_bk != scan_j) break;
        }
        ++scan_m;
        seq_t d = scan_j - A005187_val(scan_m);
        if (d > best_d) {
            best_d = d;
            rec_pos[rec_cnt++] = scan_m;
        }
    }
    return (seq_t)rec_pos[n - 1];
}
