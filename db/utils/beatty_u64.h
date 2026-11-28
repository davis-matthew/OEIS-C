/* beatty_u64: floor(m * beta) for an irrational 0 < beta < 1, exactly.
 * Shared helper of the OEIS-C database (db/utils). */
#ifndef OEISC_UTILS_BEATTY_U64_H
#define OEISC_UTILS_BEATTY_U64_H
#include <stdint.h>

/* p/q is the last continued-fraction convergent of beta with q < 2^64 (so the
 * next one has q' >= 2^64); above says whether beta > p/q.
 *
 * Exact for every 64-bit m: |beta - p/q| < 1/(q q'), so for m < q'
 * |m*beta - m*p/q| < 1/q. m*p/q is a multiple of 1/q, so its floor is the floor
 * of m*beta unless q divides m*p; then m*beta lies just above or just below
 * that integer, according to `above`. */
static inline uint64_t beatty_u64(uint64_t m, uint64_t p, uint64_t q, int above)
{
    unsigned __int128 t = (unsigned __int128)m * p;
    uint64_t k = (uint64_t)(t / q);
    if (m != 0 && t % q == 0 && !above)
        k--;
    return k;
}

#endif
