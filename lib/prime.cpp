#include <NTL/ZZ.h>
#include <maths.hpp>
#include <prime.hpp>

bool probablyPrimeFermat(const NTL::ZZ &pp, int iter) {
  if (pp < 4)
    return pp == 2 || pp == 3;

  if (!NTL::IsOdd(pp))
    return false;

  for (int i = 0; i < iter; i++) {
    // Random base a in [2, pp-2]
    NTL::ZZ a = 2 + NTL::RandomBnd(pp - 3);
    NTL::ZZ test;

    // Fermat test: a^{pp-1} mod pp == 1 ?
    modpow(test, a, pp - 1, pp);

    if (test != 1)
      return false; // definitely composite
  }

  return true; // probably prime
}

bool _checkComposite(const NTL::ZZ &n, const NTL::ZZ &a, const NTL::ZZ &d,
                     const int &s) {
  NTL::ZZ x;
  modpow(x, a, d, n);
  if (x == 1 || x == n - 1)
    return false;
  for (int r = 1; r < s; r++) {
    x = x * x % n;
    if (x == n - 1)
      return false;
  }
  return true;
}

bool millerRabin(const NTL::ZZ &n, int iter) {
  if (n < 4)
    return n == 2 || n == 3;

  if (!NTL::IsOdd(n))
    return false;

  // find s
  int s = 0;
  NTL::ZZ d = n - 1;
  while (!NTL::IsOdd(d)) {
    d >>= 1;
    s++;
  }

  for (int i = 0; i < iter; i++) {
    NTL::ZZ a = 2 + NTL::RandomBnd(n - 3);
    if (_checkComposite(n, a, d, s))
      return false;
  }
  return true;
}
