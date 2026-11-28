/*
 * A029833  A discrete version of the Mangoldt function: if n is prime then
 *          round(log(n)) else 0.
 * https://oeis.org/A029833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = round(log(n)) if n is prime, otherwise 0; round(log n) = k
 *            iff e^(k-1/2) <= n < e^(k+1/2), so it is the number of k >= 0 with
 *            n > T_k = floor(e^(k+1/2)) (e^(k+1/2) is irrational), T_k from
 *            Mathematica; exact for every 64-bit n
 * Range:     u8 n <= 65539, u16 n <= 65539, u32 n <= 65539, u64 n <= 65539,
 *            u128 n <= 65539, big any n
 * Validated: full, pass, 65539 terms through n = 65539 (2026-11-22)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

/* T_k = floor(e^(k + 1/2)), k = 0..43 (T_44 > 2^64). The old code computed
   log(n) in 32-bit fixed point and rounded 673 (log = 6.51) to 6. */
static const uint64_t A029833_T[44] = {
    1ULL, 4ULL, 12ULL, 33ULL,
    90ULL, 244ULL, 665ULL, 1808ULL,
    4914ULL, 13359ULL, 36315ULL, 98715ULL,
    268337ULL, 729416ULL, 1982759ULL, 5389698ULL,
    14650719ULL, 39824784ULL, 108254987ULL, 294267566ULL,
    799902177ULL, 2174359553ULL, 5910522063ULL, 16066464720ULL,
    43673179097ULL, 118716009132ULL, 322703570371ULL, 877199251318ULL,
    2384474784797ULL, 6481674477934ULL, 17619017951355ULL, 47893456332463ULL,
    130187912050632ULL, 353887435612259ULL, 961965785544776ULL, 2614894114445696ULL,
    7108019154642244ULL, 19321599304402836ULL, 52521552285925158ULL, 142768381181291985ULL,
    388084696243620324ULL, 1054923577702081418ULL, 2867579591680571559ULL, 7794889495725306399ULL
};

seq_t a(idx_t n)
{
    unsigned k = 0;
    if (n <= 1 || !is_prime(n)) return 0;
    while (k < 44 && (uint64_t)n > A029833_T[k]) k++;
    return (seq_t)k;
}
