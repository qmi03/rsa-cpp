#include <utils.hpp>
#include <stdexcept>
#include <vector>
#include <algorithm>

NTL::ZZ add_padding(const std::string &m, int block_size) {
    // Độ dài chuỗi đệm PS tối thiểu là 8 byte. 
    // Do đó, độ dài thông điệp tối đa = block_size - 3 (Marker) - 8 (PS) = block_size - 11
    if (m.length() > (size_t)(block_size - 11)) {
        throw std::invalid_argument("Message is too long for the given RSA block size.");
    }

    std::vector<unsigned char> block(block_size, 0);
    
    // Cấu trúc Big-Endian: 00 || 02 || PS || 00 || M
    block[0] = 0x00;
    block[1] = 0x02;

    int ps_len = block_size - m.length() - 3;
    for (int i = 0; i < ps_len; i++) {
        unsigned char r;
        do {
            // Sinh 1 byte ngẫu nhiên. Bắt buộc phải khác 0x00 để không lẫn với Separator
            r = (unsigned char)NTL::RandomBits_long(8);
        } while (r == 0x00);
        block[2 + i] = r;
    }

    block[2 + ps_len] = 0x00; // Separator

    // Nạp thông điệp M vào đuôi mảng
    for (size_t i = 0; i < m.length(); i++) {
        block[3 + ps_len + i] = m[i];
    }

    // FIX LỖI ENDIANNESS: NTL đọc mảng theo Little-Endian, ta phải lật ngược mảng lại
    std::reverse(block.begin(), block.end());

    NTL::ZZ res;
    NTL::ZZFromBytes(res, block.data(), block_size);
    return res;
}

std::string remove_padding(const NTL::ZZ &padded_m, int block_size) {
    std::vector<unsigned char> block(block_size, 0);
    
    // Đổ số ZZ ra mảng byte (NTL xuất ra theo Little-Endian)
    NTL::BytesFromZZ(block.data(), padded_m, block_size);
    
    // Lật ngược lại để đưa về chuẩn Big-Endian của mạng
    std::reverse(block.begin(), block.end());

    // Kiểm tra tính toàn vẹn của Padding Marker
    if (block[0] != 0x00 || block[1] != 0x02) {
        throw std::runtime_error("Decryption failed: Invalid PKCS#1 v1.5 padding marker.");
    }

    // Quét tìm byte Separator 0x00
    int separator_idx = -1;
    for (int i = 2; i < block_size; i++) {
        if (block[i] == 0x00) {
            separator_idx = i;
            break;
        }
    }

    // Chuỗi PS phải dài ít nhất 8 byte -> Separator phải nằm ở vị trí >= 10
    if (separator_idx < 10) { 
        throw std::runtime_error("Decryption failed: Invalid padding string length or missing separator.");
    }

    // Trích xuất chuỗi gốc
    std::string m = "";
    for (int i = separator_idx + 1; i < block_size; i++) {
        m += (char)block[i];
    }

    return m;
}