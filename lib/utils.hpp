#ifndef UTILS_HPP
#define UTILS_HPP

#include <NTL/ZZ.h>
#include <string>

/// Đệm chuỗi theo chuẩn PKCS#1 v1.5
/// @param m          Chuỗi văn bản gốc (Plaintext)
/// @param block_size Kích thước của khóa RSA tính bằng byte (VD: 1024 bit = 128 byte)
/// @return           Khối dữ liệu đã đệm dưới dạng số lớn NTL::ZZ
NTL::ZZ add_padding(const std::string &m, int block_size);

/// Gỡ đệm PKCS#1 v1.5 để lấy lại chuỗi gốc
/// @param padded_m   Khối dữ liệu NTL::ZZ sau khi giải mã
/// @param block_size Kích thước của khóa RSA tính bằng byte
/// @return           Chuỗi văn bản gốc. Ném ngoại lệ nếu Padding sai định dạng.
std::string remove_padding(const NTL::ZZ &padded_m, int block_size);

#endif // UTILS_HPP