/*
 * A180600  a(n+1) = a(n) if A180458(n+1) = A180458(n), otherwise a(n+1) =
 *          a(n)+1.
 * https://oeis.org/A180600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(1) = 1; a(n+1) = a(n) + min(1, A180458(n+1)-A180458(n)), where
 *            A180458(n) = largest decimal palindrome <= prime(n). Computed by
 *            a sieve plus a downward palindrome search
 * Range:     u8 n <= 56, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   build_primes_upto, is_palindrome_base
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/build_primes_upto.h"
#include "../utils/is_palindrome_base.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    uint64_t *primes = NULL;
    size_t cnt = 0;
    idx_t limit = 100;
    for (;;) {
        build_primes_upto(limit, &primes, &cnt);
        if ((idx_t)cnt >= n) break;
        if (primes) { free(primes); primes = NULL; }
        limit *= 2;
    }

    seq_t cur = 0;      /* current palindrome value of A180458 */
    seq_t res = 0;
    for (idx_t i = 0; i < n; i++) {
        seq_t p = (seq_t)primes[i];
        seq_t q = p;
        /* search downward; stop at cur (a palindrome <= p) */
        while (q > cur && !is_palindrome_base(q, 10)) --q;
        if (i == 0) {
            res = 1;
            cur = q;
        } else if (q != cur) {
            res++;
            cur = q;
        }
    }
    if (primes) free(primes);
    return res;
}
