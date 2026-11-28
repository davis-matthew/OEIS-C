/*
 * A045898  a(n) = one of five triples of directions in n-th triple of moves
 *          in the optimal solution of the Tower of Hanoi; it is a squarefree
 *          sequence over a five-letter alphabet.
 * https://oeis.org/A045898
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = class of the 6-term string A101608(6n-5..6n), mapped
 *            121323->1, 123132->2, 213123->3, 123123->4, 213132->5
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline int A045898_f(int v)
{
    return (v == 1) ? 1 : (v == 2) ? 3 : 2;
}

static int A045898_h(idx_t n)
{
    if (n <= 4) {
        switch (n) {
            case 1: return 1;
            case 2: return 2;
            case 3: return 1;
            default: return 3;
        }
    }
    switch (n & 3U) {
        case 1U: { idx_t k = (n - 1) >> 2; return (int)(k % 3) + 1; }
        case 2U: { idx_t k = (n - 2) >> 2; return (int)((k + 1) % 3) + 1; }
        case 3U: { idx_t k = (n - 3) >> 2; return A045898_f(A045898_h(2 * k + 1)); }
        default: { idx_t k = (n - 4) >> 2; return A045898_f(A045898_h(2 * k + 2)); }
    }
}

seq_t a(idx_t n)
{
    unsigned code = 0;
    idx_t base = 6 * n - 5;
    int i;
    for (i = 0; i < 6; i++)
        code = code * 4 + (unsigned)A045898_h(base + (idx_t)i);
    /* 121323 */ if (code == ((((((1u*4+2)*4+1)*4+3)*4+2)*4)+3)) return (seq_t)1;
    /* 123132 */ if (code == ((((((1u*4+2)*4+3)*4+1)*4+3)*4)+2)) return (seq_t)2;
    /* 213123 */ if (code == ((((((2u*4+1)*4+3)*4+1)*4+2)*4)+3)) return (seq_t)3;
    /* 123123 */ if (code == ((((((1u*4+2)*4+3)*4+1)*4+2)*4)+3)) return (seq_t)4;
    return (seq_t)5;
}
