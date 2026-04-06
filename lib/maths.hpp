#ifndef MATHS_HPP
#define MATHS_HPP
#include <NTL/ZZ.h>

/// Binary exponentiation: res = a^e  (no modulo)
///
/// @param res output: result
/// @param a   base
/// @param e   exponent
void binpow(NTL::ZZ &res, const NTL::ZZ &a, const NTL::ZZ &e);

/// Modular exponentiation: res = a^e mod m
/// Core operation for RSA encryption (m^e mod n) and decryption (c^d mod n)
///
/// @param res output: result
/// @param a   base
/// @param e   exponent
/// @param m   modulus
void modpow(NTL::ZZ &res, const NTL::ZZ &a, const NTL::ZZ &e, const NTL::ZZ &m);

/// Euclidean algorithm: n = gcd(a, b)
///
/// @param n output: gcd value
/// @param a first number
/// @param b second number
void gcd(NTL::ZZ &n, const NTL::ZZ &a, const NTL::ZZ &b);

/// Extended Euclidean algorithm
/// Computes g = gcd(a,b) and integers x,y such that ax + by = g
///
/// @param g output: gcd(a,b)
/// @param a first number
/// @param b second number
/// @param x output: coefficient x
/// @param y output: coefficient y
void xgcd(NTL::ZZ &g, const NTL::ZZ &a, const NTL::ZZ &b, NTL::ZZ &x,
          NTL::ZZ &y);

/// Modular inverse: finds x such that a * x ≡ 1 (mod m)
///
/// @param x output: modular inverse (in [0, m-1]) if exists
/// @param a number to invert
/// @param m modulus
/// @return  true if inverse exists, false otherwise
bool modinv(NTL::ZZ &x, const NTL::ZZ &a, const NTL::ZZ &m);
#endif // !MATHS_HPP
