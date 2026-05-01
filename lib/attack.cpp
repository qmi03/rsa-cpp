#include <attack.hpp>
#include <maths.hpp>

NTL::ZZ pollards_rho(const NTL::ZZ& n) {
    // Bắt các trường hợp n chẵn (hiếm khi xảy ra trong RSA nhưng vẫn phải chặn)
    if (n % 2 == 0) return NTL::ZZ(2);

    NTL::ZZ x = NTL::ZZ(2); // Rùa
    NTL::ZZ y = NTL::ZZ(2); // Thỏ
    NTL::ZZ d = NTL::ZZ(1);
    NTL::ZZ c = NTL::ZZ(1); // Hằng số cho hàm f(x) = x^2 + c

    while (d == 1) {
        // Rùa chạy 1 bước: x = (x^2 + 1) mod n
        x = (x * x + c) % n;

        // Thỏ chạy 2 bước: y = f(f(y))
        y = (y * y + c) % n;
        y = (y * y + c) % n;

        // Tính khoảng cách |x - y|
        NTL::ZZ diff = x - y;
        if (diff < 0) diff = -diff; // Lấy trị tuyệt đối

        // Kiểm tra chu trình bằng GCD
        gcd(d, diff, n);
    }

    // Nếu d == n, thuật toán rơi vào chu trình tầm thường, thất bại.
    if (d == n) return NTL::ZZ(0); 

    // Hack thành công, d chính là p hoặc q
    return d; 
}

NTL::ZZ wieners_attack(const NTL::ZZ& e, const NTL::ZZ& n) {
    // Khởi tạo các giá trị cho giản phân (k_{-2}, k_{-1}, d_{-2}, d_{-1})
    NTL::ZZ k_m2(0), k_m1(1);
    NTL::ZZ d_m2(1), d_m1(0);

    NTL::ZZ a = e;
    NTL::ZZ b = n;
    NTL::ZZ q, r;

    // Khai triển liên phân số của e/n
    while (b > 0) {
        q = a / b;
        r = a % b;

        // Tính tử số (k) và mẫu số (d) của giản phân hiện tại
        NTL::ZZ k_i = q * k_m1 + k_m2;
        NTL::ZZ d_i = q * d_m1 + d_m2;

        // Cập nhật cho vòng lặp tiếp theo
        k_m2 = k_m1; k_m1 = k_i;
        d_m2 = d_m1; d_m1 = d_i;
        a = b; b = r;

        // Bỏ qua nếu k = 0 hoặc d chẵn (khóa d luôn phải là số lẻ)
        if (k_i == 0 || (d_i % 2 == 0)) continue;

        // --- KIỂM TRA ỨNG VIÊN d_i ---
        // Ta có: e*d = k*phi(n) + 1  => phi(n) = (e*d - 1) / k
        NTL::ZZ ed_minus_1 = e * d_i - 1;
        if (ed_minus_1 % k_i != 0) continue; // Nếu không chia hết, d_i sai

        NTL::ZZ phi = ed_minus_1 / k_i;
        
        // Biết n và phi, ta có tổng p + q = n - phi + 1
        NTL::ZZ sum_pq = n - phi + 1;
        
        // p và q là 2 nghiệm của phương trình x^2 - (sum_pq)*x + n = 0
        // Tính Delta = (sum_pq)^2 - 4n
        NTL::ZZ sum_pq_sq = sum_pq * sum_pq;
        NTL::ZZ four_n = 4 * n;
        
        if (sum_pq_sq < four_n) continue; // Delta âm, loại
        
        NTL::ZZ delta = sum_pq_sq - four_n;
        NTL::ZZ sqrt_delta = NTL::SqrRoot(delta); // Tính căn bậc 2 nguyên

        // Nếu Delta là một số chính phương hoàn hảo => Nghiệm nguyên => Tìm đúng d!
        if (sqrt_delta * sqrt_delta == delta) {
            // Kiểm tra nghiệm p, q có chẵn/lẻ hợp lệ không
            if ((sum_pq + sqrt_delta) % 2 == 0) {
                return d_i; // Hack thành công!
            }
        }
    }

    return NTL::ZZ(0); // Thất bại (có thể d được chọn an toàn, không bị dính Wiener)
}