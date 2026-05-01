#include <NTL/ZZ.h>
#include <iostream>
#include <chrono>
#include <prime.hpp>
#include <maths.hpp>
#include <utils.hpp>
#include <rsa.hpp>
#include <attack.hpp>

int main() {
  std::cout
      << "RSA Implementation from Scratch\n";
  std::cout
      << "===============================\n\n";

  // const int bits = 2048;
  // const int block_size = bits/8; // block size in bytes
  const NTL::ZZ e = NTL::ZZ(65537);

  // NTL::ZZ n, pub_e, d, p, q;

  // std::cout << "Generating " << bits << "-bit RSA keys...\n";
  // rsa_keygen(bits, e, n, pub_e, d, p, q);

  // std::cout << "n  = " << n << "\n";
  // std::cout << "e  = " << pub_e << "\n";
  // std::cout << "d  = " << d << "\n";
  // std::cout << "p  = " << p << "\n";
  // std::cout << "q  = " << q << "\n\n";

  // // Test message
  // // NTL::ZZ m = NTL::ZZ(1234567890123456789LL);
  // std::string m = "Hello, World! This is a test message for RSA encryption and decryption.";
  // NTL::ZZ m_padded = add_padding(m, block_size);
  // NTL::ZZ c, decrypted;

  // std::cout << "Original message m = " << m << "\n";

  // // rsa_encrypt(c, m, pub_e, n);
  // rsa_encrypt(c, m_padded, pub_e, n);
  // std::cout << "Ciphertext     c = " << c << "\n";

  // // rsa_decrypt(decrypted, c, d, n);
  // // std::string m_decrypted = remove_padding(decrypted, block_size);
  // // std::cout << "Decrypted      m = " << m_decrypted << "\n";

  // // if (m_decrypted == m)
  // //   std::cout << "\nSuccess: Encryption + Decryption works correctly!\n";
  // // else
  // //   std::cout << "\nError: Decryption failed!\n";

  // const int TEST_ITERATIONS = 100; // CHẠY 5000 LẦN
  // std::cout << "\nRunning Benchmark (" << TEST_ITERATIONS << " iterations)...\n";

  // // === TEST 1: GIẢI MÃ THƯỜNG ===
  // auto start_std = std::chrono::high_resolution_clock::now();
  // NTL::ZZ decrypted_std;
  // for (int i = 0; i < TEST_ITERATIONS; i++) {
  //   rsa_decrypt(decrypted_std, c, d, n);
  // }
  // auto end_std = std::chrono::high_resolution_clock::now();
  // std::chrono::duration<double> time_std = end_std - start_std;

  // // === TEST 2: GIẢI MÃ BẰNG CRT ===
  // auto start_crt = std::chrono::high_resolution_clock::now();
  // NTL::ZZ decrypted_crt;
  // for (int i = 0; i < TEST_ITERATIONS; i++) {
  //   rsa_decrypt_crt(decrypted_crt, c, d, p, q);
  // }
  // auto end_crt = std::chrono::high_resolution_clock::now();
  // std::chrono::duration<double> time_crt = end_crt - start_crt;

  // // === TEST 3: GIẢI MÃ BẰNG CRT KẾT HỢP RSA BLINDING ===
  // auto start_crt_blind = std::chrono::high_resolution_clock::now();
  // NTL::ZZ decrypted_crt_blind;
  // for (int i = 0; i < TEST_ITERATIONS; i++) {
  //   rsa_decrypt_crt_blind(decrypted_crt_blind, c, d, p, q);
  // }
  // auto end_crt_blind = std::chrono::high_resolution_clock::now();
  // std::chrono::duration<double> time_crt_blind = end_crt_blind - start_crt_blind;

  // std::cout << "\n=== PERFORMANCE REPORT ===\n";
  // std::cout << "Standard Decryption Time : " << time_std.count() << " seconds\n";
  // std::cout << "CRT Decryption Time      : " << time_crt.count() << " seconds\n";
  // std::cout << "CRT + Blinding Time      : " << time_crt_blind.count() << " seconds\n";
  // std::cout << "Speedup (CRT)            : " << time_std.count() / time_crt.count() << "x\n";
  // std::cout << "Speedup (CRT + Blinding) : " << time_std.count() / time_crt_blind.count() << "x\n";

  // std::cout << "\n=========================================\n";
  // std::cout << "SECURITY AUDIT: POLLARD'S RHO ATTACK DEMO\n";
  // std::cout << "=========================================\n\n";

  // // Cố tình tạo một hệ mã siêu yếu (khoảng 64-bit) để test
  // int weak_bits = 64; 
  // NTL::ZZ weak_n, weak_e, weak_d, weak_p, weak_q;

  // std::cout << "Generating WEAK " << weak_bits << "-bit RSA key...\n";
  // rsa_keygen(weak_bits, e, weak_n, weak_e, weak_d, weak_p, weak_q);

  // std::cout << "Target Modulus (n) = " << weak_n << "\n";
  // std::cout << "Target (p)         = " << weak_p << " (Kept Secret)\n";
  // std::cout << "Target (q)         = " << weak_q << " (Kept Secret)\n\n";

  // std::cout << "[ATTACKER] Launching Pollard's Rho...\n";
  // auto start_hack = std::chrono::high_resolution_clock::now();

  // // KẺ TẤN CÔNG CHỈ BIẾT ĐÚNG MỖI 'n'
  // NTL::ZZ hacked_factor = pollards_rho(weak_n); 

  // auto end_hack = std::chrono::high_resolution_clock::now();
  // std::chrono::duration<double, std::milli> hack_time = end_hack - start_hack;

  // if (hacked_factor != 0) {
  //     NTL::ZZ hacked_p = hacked_factor;
  //     NTL::ZZ hacked_q = weak_n / hacked_factor;

  //     std::cout << "[CRITICAL BREACH] Modulus factored successfully!\n";
  //     std::cout << "Found Factor 1: " << hacked_p << "\n";
  //     std::cout << "Found Factor 2: " << hacked_q << "\n";
  //     std::cout << "Time to hack  : " << hack_time.count() << " milliseconds\n";

  //     if ((hacked_p == weak_p && hacked_q == weak_q) || (hacked_p == weak_q && hacked_q == weak_p)) {
  //         std::cout << "=> VERDICT: The extracted primes EXACTLY MATCH the secret keys!\n";
  //     }
  // } else {
  //     std::cout << "[FAILED] Pollard's Rho fell into a trivial cycle.\n";
  // }

  std::cout << "\n=========================================\n";
  std::cout << "SECURITY AUDIT: WIENER'S ATTACK DEMO\n";
  std::cout << "=========================================\n\n";

  NTL::ZZ w_p, w_q, w_n, w_phi, w_e, w_d;

  std::cout << "Generating 1024-bit RSA key with DANGEROUSLY SMALL 'd'...\n";
  // Tự tay sinh khóa có d yếu để demo
  do {
      w_p = NTL::RandomLen_ZZ(512);
  } while (!millerRabin(w_p, 20));

  do {
      w_q = NTL::RandomLen_ZZ(512);
  } while (!millerRabin(w_q, 20) || w_p == w_q);

  w_n = w_p * w_q;
  w_phi = (w_p - 1) * (w_q - 1);

  // CỐ TÌNH sinh khóa d siêu nhỏ (khoảng 128-bit) thay vì 1024-bit
  do {
      w_d = NTL::RandomLen_ZZ(128);
      NTL::ZZ g; gcd(g, w_d, w_phi);
      if (g == 1) break;
  } while (true);

  // Tính ngược ra khóa công khai e (e sẽ rất khổng lồ)
  modinv(w_e, w_d, w_phi);

  std::cout << "Public Modulus (n): " << NTL::NumBits(w_n) << "-bit\n";
  std::cout << "Public Exponent (e): " << NTL::NumBits(w_e) << "-bit\n";
  std::cout << "Secret Key (d)     : " << NTL::NumBits(w_d) << "-bit (Kept Secret)\n\n";

  std::cout << "[ATTACKER] Launching Wiener's Attack using Continued Fractions...\n";
  auto start_wiener = std::chrono::high_resolution_clock::now();

  // KẺ TẤN CÔNG BẮT ĐẦU PHÂN TÍCH CHỈ VỚI (e, n)
  NTL::ZZ hacked_d = wieners_attack(w_e, w_n);

  auto end_wiener = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> wiener_time = end_wiener - start_wiener;

  if (hacked_d != 0) {
      std::cout << "[CRITICAL BREACH] Private Key 'd' recovered successfully!\n";
      std::cout << "Time to hack: " << wiener_time.count() << " milliseconds\n";
      
      if (hacked_d == w_d) {
          std::cout << "=> VERDICT: The extracted key is the EXACT secret key!\n";
      }
  } else {
      std::cout << "[FAILED] Wiener's attack could not find the key.\n";
  }

  return 0;
}
