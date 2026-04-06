#ifndef PRIME_HPP
#define PRIME_HPP
#include <NTL/ZZ.h>

/// Probabilistic primality test using Fermat's Little Theorem
/// Tests whether pp is probably prime by checking a^{pp-1} ≡ 1 mod pp for
/// random bases a.
///
/// @param pp    number to test for primality
/// @param iter  number of random bases to test (default = 5)
/// @return      true if probably prime, false if definitely composite
bool probablyPrimeFermat(const NTL::ZZ &pp, int iter = 5);

/// Miller-Rabin probabilistic primality test (much stronger than Fermat)
/// Recommended for real RSA prime generation.
///
/// @param n    number to test for primality
/// @param iter number of random bases to test (default = 5)
/// @return     true if probably prime, false if definitely composite
bool millerRabin(const NTL::ZZ &n, int iter = 5);
#endif // !PRIME_HPP
