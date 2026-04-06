#include <NTL/ZZ.h>
#include <cassert>
#include <iostream>
#include <maths.hpp>
#include <prime.hpp>
#include <rsa.hpp>

void assert_equal(const NTL::ZZ &actual, const NTL::ZZ &expected,
                  const char *test_name) {
  if (actual != expected) {
    std::cerr << "FAIL: " << test_name << "\n";
    std::cerr << "  Expected: " << expected << "\n";
    std::cerr << "  Got:      " << actual << "\n";
    assert(false);
  }
}

void test_binpow() {
  std::cout << "Testing binpow...\n";
  NTL::ZZ res;

  binpow(res, NTL::ZZ(2), NTL::ZZ(10));
  assert_equal(res, NTL::ZZ(1024), "2^10");

  binpow(res, NTL::ZZ(3), NTL::ZZ(5));
  assert_equal(res, NTL::ZZ(243), "3^5");

  binpow(res, NTL::ZZ(5), NTL::ZZ(0));
  assert_equal(res, NTL::ZZ(1), "5^0");

  std::cout << "  binpow: OK\n";
}

void test_modpow() {
  std::cout << "Testing modpow...\n";
  NTL::ZZ res;

  modpow(res, NTL::ZZ(2), NTL::ZZ(10), NTL::ZZ(1000));
  assert_equal(res, NTL::ZZ(24), "2^10 mod 1000");

  modpow(res, NTL::ZZ(5), NTL::ZZ(100), NTL::ZZ(21));
  assert_equal(res, NTL::ZZ(16), "5^100 mod 21");

  std::cout << "  modpow: OK\n";
}

void test_gcd_xgcd_modinv() {
  std::cout << "Testing gcd, xgcd, modinv...\n";
  NTL::ZZ g, x, y, inv;

  gcd(g, NTL::ZZ(48), NTL::ZZ(18));
  assert_equal(g, NTL::ZZ(6), "gcd(48,18)");

  xgcd(g, NTL::ZZ(48), NTL::ZZ(18), x, y);
  assert_equal(g, NTL::ZZ(6), "xgcd g");
  assert_equal(48 * x + 18 * y, NTL::ZZ(6), "xgcd equation");

  assert(modinv(inv, NTL::ZZ(5), NTL::ZZ(21)));
  assert_equal(inv, NTL::ZZ(17), "5^{-1} mod 21");
  assert_equal((NTL::ZZ(5) * inv) % NTL::ZZ(21), NTL::ZZ(1), "modinv check");

  std::cout << "  gcd/xgcd/modinv: OK\n";
}

void test_primes() {
  std::cout << "Testing primality tests...\n";

  NTL::ZZ primes[7] = {NTL::ZZ(2),   NTL::ZZ(3),   NTL::ZZ(5),    NTL::ZZ(17),
                       NTL::ZZ(101), NTL::ZZ(997), NTL::ZZ(10007)};

  for (int i = 0; i < 7; i++) {
    assert(probablyPrimeFermat(primes[i], 15));
    assert(millerRabin(primes[i], 15));
  }

  NTL::ZZ composites[5] = {NTL::ZZ(4), NTL::ZZ(9), NTL::ZZ(15), NTL::ZZ(91),
                           NTL::ZZ(341)};

  for (int i = 0; i < 5; i++) {
    // Fermat may fail on 341, Miller-Rabin should not
    if (composites[i] != NTL::ZZ(341)) {
      assert(!probablyPrimeFermat(composites[i], 10));
    }
    assert(!millerRabin(composites[i], 10));
  }

  std::cout << "  primality (Fermat + Miller-Rabin): OK\n";
}

void test_rsa() {
  std::cout << "Testing RSA keygen + encrypt/decrypt...\n";

  const int bits = 1000;
  const NTL::ZZ e = NTL::ZZ(65537);

  NTL::ZZ n, pub_e, d;
  rsa_keygen(bits, e, n, pub_e, d);

  NTL::ZZ m = NTL::ZZ(1234567890123456789LL);
  NTL::ZZ c, decrypted;

  rsa_encrypt(c, m, pub_e, n);
  rsa_decrypt(decrypted, c, d, n);

  assert_equal(decrypted, m, "RSA encrypt + decrypt");

  std::cout << "  RSA: OK\n";
}

int main() {
  std::cout << "RSA Library - Tests\n";
  std::cout << "===================\n\n";

  test_binpow();
  test_modpow();
  test_gcd_xgcd_modinv();
  test_primes();
  test_rsa();

  std::cout << "\nAll tests PASSED successfully!\n";
  return 0;
}
