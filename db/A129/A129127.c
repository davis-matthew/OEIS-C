/*
 * A129127  An irregular table of node numbers (in order of appearance) which
 *          generate two children in the tree described by A128628 and
 *          A129129.
 * https://oeis.org/A129127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = Heinz-type number of the n-th partition without 1s (rows
 *            m = 2,3,..., reverse-lex order): the product of prime(x) over
 *            its parts x, with the smallest part x replaced by prime(x-1);
 *            computed by enumeration
 * Range:     u8 n <= 29, u16 n <= 29, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A129127_nthprime(unsigned k)
{
    uint64_t c = 1;
    unsigned cnt = 0;
    while (cnt < k) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) cnt++;
    }
    return c;
}

static idx_t A129127_target;
static idx_t A129127_count;
static int A129127_stack[1024];
static seq_t A129127_result;

static bool A129127_gen(int rem, int maxpart, int depth)
{
    if (rem == 0) {
        A129127_count++;
        if (A129127_count == A129127_target) {
            seq_t r = 1;
            for (int i = 0; i < depth; i++) {
                int x = A129127_stack[i];
                if (i == depth - 1) x--;
                r *= (seq_t)A129127_nthprime((unsigned)x);
            }
            A129127_result = r;
            return true;
        }
        return false;
    }
    int top = maxpart < rem ? maxpart : rem;
    for (int part = top; part >= 2; part--) {
        if (rem - part == 1) continue;
        A129127_stack[depth] = part;
        if (A129127_gen(rem - part, part, depth + 1)) return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A129127_target = n;
    A129127_count = 0;
    for (int m = 2;; m++) {
        if (A129127_gen(m, m, 0)) break;
    }
    return A129127_result;
}
