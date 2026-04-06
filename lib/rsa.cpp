#include <NTL/ZZ.h>
#include <maths.hpp>
#include <prime.hpp>
#include <rsa.hpp>

void rsa_keygen(int bits, const NTL::ZZ &e, NTL::ZZ &n, NTL::ZZ &e_out,
                NTL::ZZ &d) {
  e_out = e;

  NTL::ZZ p, q, phi;

  while (true) {
    // Generate two large primes
    do {
      p = NTL::RandomLen_ZZ(bits / 2);
    } while (!millerRabin(p, 20));

    do {
      q = NTL::RandomLen_ZZ(bits / 2);
    } while (!millerRabin(q, 20) || p == q);

    n = p * q;
    phi = (p - 1) * (q - 1);

    // Check that e and phi are coprime
    NTL::ZZ g;
    gcd(g, e, phi);
    if (g == 1)
      break;
  }

  // Compute private key d = e^{-1} mod phi
  modinv(d, e, phi);
}

void rsa_encrypt(NTL::ZZ &c, const NTL::ZZ &m, const NTL::ZZ &e,
                 const NTL::ZZ &n) {
  modpow(c, m, e, n);
}

void rsa_decrypt(NTL::ZZ &m, const NTL::ZZ &c, const NTL::ZZ &d,
                 const NTL::ZZ &n) {
  modpow(m, c, d, n);
}
