#ifndef ATTACK_HPP
#define ATTACK_HPP
#include <NTL/ZZ.h>

/// Thuật toán phân tích thừa số nguyên Pollard's Rho
/// @param n Mô-đun cần phá (n = p * q)
/// @return Một thừa số không tầm thường của n (p hoặc q). Trả về 0 nếu thất bại.
NTL::ZZ pollards_rho(const NTL::ZZ& n);

/// Tấn công Wiener phá khóa bí mật d yếu
/// @param e Khóa công khai
/// @param n Mô-đun
/// @return Khóa bí mật d. Trả về 0 nếu thất bại (d không đủ yếu)
NTL::ZZ wieners_attack(const NTL::ZZ& e, const NTL::ZZ& n);

#endif // ATTACK_HPP