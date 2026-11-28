/*
 * A025506  Least k such that first k terms of A006928 contain n more 1's than
 *          2's.
 * https://oeis.org/A025506
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the first k terms of A006928
 *            (1,2,1,1,2,1,2,2,...) have n more 1's than 2's; computed by
 *            generating the Kolakoski sequence and recording the first k at
 *            which each new running maximum of (#1 - #2) is reached. a(0)=2
 * Range:     u8 n <= 3, u16 n <= 12, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: full, pass, 65 terms through n = 64 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A025506_s = NULL;   /* Kolakoski sequence, 1-indexed */
static idx_t A025506_cap = 0, A025506_len = 0, A025506_j = 0;
static idx_t *A025506_rec = NULL;         /* rec[m] = first k with balance m, m>=1 */
static idx_t A025506_rcap = 0, A025506_cnt = 0;  /* cnt = max balance reached */
static idx_t A025506_k = 0;
static long long A025506_bal = 0;

static void A025506_push(unsigned char v) {
    if (A025506_len + 1 >= A025506_cap) {
        idx_t nc = A025506_cap ? A025506_cap * 2 : 64;
        A025506_s = (unsigned char *)realloc(A025506_s, (size_t)nc);
        A025506_cap = nc;
    }
    A025506_s[++A025506_len] = v;
}

static void A025506_init(void) {
    A025506_push(1); A025506_push(2); A025506_push(2);
    A025506_j = 3;
}

static void A025506_ensure(idx_t need) {
    while (A025506_len < need) {
        unsigned char v = (unsigned char)(3 - A025506_s[A025506_len]);
        unsigned char r = A025506_s[A025506_j];
        unsigned char t;
        for (t = 0; t < r; t++) A025506_push(v);
        A025506_j++;
    }
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)2;
    if (A025506_s == NULL) A025506_init();
    while (A025506_cnt < n) {
        unsigned char t;
        A025506_k++;
        if (A025506_k == 1) t = 1;
        else {
            A025506_ensure(A025506_k + 1);
            t = A025506_s[A025506_k + 1];
        }
        if (t == 1) A025506_bal++; else A025506_bal--;
        if (A025506_bal == (long long)A025506_cnt + 1) {
            if (A025506_cnt + 2 >= A025506_rcap) {
                idx_t nc = A025506_rcap ? A025506_rcap * 2 : 64;
                A025506_rec = (idx_t *)realloc(A025506_rec, (size_t)nc * sizeof(idx_t));
                A025506_rcap = nc;
            }
            A025506_cnt++;
            A025506_rec[A025506_cnt] = A025506_k;
        }
    }
    return (seq_t)A025506_rec[n];
}
