#ifndef RSA_HPP
#define RSA_HPP
#include <NTL/ZZ.h>

/// Generate RSA key pair (n, e, d)
/// @param bits     bit length of modulus n (recommended 1024 or 2048)
/// @param e        public exponent (usually 65537)
/// @param n        output: modulus n = p*q
/// @param e_out    output: public exponent
/// @param d        output: private exponent
void rsa_keygen(int bits, const NTL::ZZ &e, NTL::ZZ &n, NTL::ZZ &e_out, NTL::ZZ &d);

/// RSA encryption: c = m^e mod n
/// @param c  output: ciphertext
/// @param m  plaintext (must be < n)
/// @param e  public exponent
/// @param n  modulus
void rsa_encrypt(NTL::ZZ &c, const NTL::ZZ &m, const NTL::ZZ &e, const NTL::ZZ &n);

/// RSA decryption: m = c^d mod n
/// @param m  output: recovered plaintext
/// @param c  ciphertext
/// @param d  private exponent
/// @param n  modulus
void rsa_decrypt(NTL::ZZ &m, const NTL::ZZ &c, const NTL::ZZ &d, const NTL::ZZ &n);

#endif // !RSA_HPP
