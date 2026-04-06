#include <NTL/ZZ.h>
#include <iostream>
#include <prime.hpp>
#include <rsa.hpp>

int main() {
  std::cout
      << "RSA Implementation from Scratch\n";
  std::cout
      << "===============================\n\n";

  const int bits = 1024;
  const NTL::ZZ e = NTL::ZZ(65537);

  NTL::ZZ n, pub_e, d;

  std::cout << "Generating " << bits << "-bit RSA keys...\n";
  rsa_keygen(bits, e, n, pub_e, d);

  std::cout << "n  = " << n << "\n";
  std::cout << "e  = " << pub_e << "\n";
  std::cout << "d  = " << d << "\n\n";

  // Test message
  NTL::ZZ m = NTL::ZZ(1234567890123456789LL);
  NTL::ZZ c, decrypted;

  std::cout << "Original message m = " << m << "\n";

  rsa_encrypt(c, m, pub_e, n);
  std::cout << "Ciphertext     c = " << c << "\n";

  rsa_decrypt(decrypted, c, d, n);
  std::cout << "Decrypted      m = " << decrypted << "\n";

  if (decrypted == m)
    std::cout << "\nSuccess: Encryption + Decryption works correctly!\n";
  else
    std::cout << "\nError: Decryption failed!\n";

  return 0;
}
