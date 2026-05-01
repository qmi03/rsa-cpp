#include <NTL/ZZ.h>
#include <maths.hpp>
#include <prime.hpp>
#include <rsa.hpp>

void rsa_keygen(int bits, const NTL::ZZ &e, NTL::ZZ &n, NTL::ZZ &e_out,
                NTL::ZZ &d, NTL::ZZ &p_out, NTL::ZZ &q_out) {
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

  p_out = p;
  q_out = q;
}

void rsa_encrypt(NTL::ZZ &c, const NTL::ZZ &m, const NTL::ZZ &e,
                 const NTL::ZZ &n) {
  modpow(c, m, e, n);
}

void rsa_decrypt(NTL::ZZ &m, const NTL::ZZ &c, const NTL::ZZ &d,
                 const NTL::ZZ &n) {
  modpow(m, c, d, n);
}

void rsa_decrypt_crt(NTL::ZZ &m, const NTL::ZZ &c, const NTL::ZZ &d, const NTL::ZZ &p, const NTL::ZZ &q) {
  // 1. Tính số mũ rút gọn
  NTL::ZZ dp = d % (p - 1);
  NTL::ZZ dq = d % (q - 1);

  // 2. Tính toán trên 2 vành modulo nhỏ (512-bit)
  NTL::ZZ m1, m2;
  modpow(m1, c, dp, p);
  modpow(m2, c, dq, q);

  // 3. Tìm nghịch đảo của q trên vành p
  NTL::ZZ q_inv;
  modinv(q_inv, q, p);

  // 4. Công thức Garner: m = m2 + h * q
  // Tính h = (q_inv * (m1 - m2)) mod p
  NTL::ZZ h = (m1 - m2) % p;
  if (h < 0) {
      h += p; // Rất quan trọng: Xử lý số âm trong C++ trước khi nhân
  }
  h = (h * q_inv) % p;

  m = m2 + h * q;
}

void rsa_decrypt_crt_blind(NTL::ZZ &m, const NTL::ZZ &c, const NTL::ZZ &d, const NTL::ZZ &p, const NTL::ZZ &q) {
  NTL::ZZ n = p * q;
  NTL::ZZ pub_e = NTL::ZZ(65537);

  // 1. RSA Blind
  NTL::ZZ r;
  NTL::ZZ g;
  while (true) {
    r = NTL::RandomBnd(n - 1) + 1; // random r in [1, n-1]
    gcd(g, r , n);
    if (g == 1) {
      break; // dảm bảo r và n nguyen to cung nhau
    }
  }

  NTL::ZZ r_e, r_inv;
  modpow(r_e, r, pub_e, n); // r^e mod n
  modinv(r_inv, r, n); // r^{-1} mod n

  // Tạo ciphertext bị mù: c' = c * r^e mod n
  NTL::ZZ c_blinded = (c * r_e) % n; // c' = c * r^e mod n

  // 2. Giai ma bang CRT tren ban ma da lam mu
  // 2.1. Tính số mũ rút gọn
  NTL::ZZ dp = d % (p - 1);
  NTL::ZZ dq = d % (q - 1);

  // 2.2. Tính toán trên 2 vành modulo nhỏ (512-bit)
  NTL::ZZ m1, m2;
  modpow(m1, c_blinded, dp, p);
  modpow(m2, c_blinded, dq, q);

  // 2.3. Tìm nghịch đảo của q trên vành p
  NTL::ZZ q_inv;
  modinv(q_inv, q, p);

  // 2.4. Công thức Garner: m = m2 + h * q
  // Tính h = (q_inv * (m1 - m2)) mod p
  NTL::ZZ h = (m1 - m2) % p;
  if (h < 0) {
      h += p; // Rất quan trọng: Xử lý số âm trong C++ trước khi nhân
  }
  h = (h * q_inv) % p;

  NTL::ZZ m_blinded = m2 + h * q;

  // 3. Unblind m = m' * r^{-1} mod n
  m = (m_blinded * r_inv) % n;
}
