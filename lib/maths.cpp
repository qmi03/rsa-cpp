#include <algorithm>
#include <maths.hpp>
#include <tuple>

void binpow(NTL::ZZ &res, const NTL::ZZ &a, const NTL::ZZ &e) {
  res = 1;
  NTL::ZZ a_copy{a};
  NTL::ZZ e_copy{e};
  while (e_copy > 0) {
    if (NTL::IsOdd(e_copy))
      res = res * a_copy;
    a_copy = a_copy * a_copy;
    e_copy >>= 1;
  }
}

void modpow(NTL::ZZ &res, const NTL::ZZ &a, const NTL::ZZ &e,
            const NTL::ZZ &m) {
  res = 1;
  NTL::ZZ a_copy{a};
  NTL::ZZ e_copy{e};
  a_copy = a_copy % m;
  while (e_copy > 0) {
    if (NTL::IsOdd(e_copy))
      res = (res * a_copy) % m;
    a_copy = (a_copy * a_copy) % m;
    e_copy >>= 1;
  }
}

void gcd(NTL::ZZ &n, const NTL::ZZ &a, const NTL::ZZ &b) {
  NTL::ZZ x{a};
  NTL::ZZ y{b};
  while (y != 0) {
    x %= y;
    std::swap(x, y);
  }
  n = x;
}

void xgcd(NTL::ZZ &g, const NTL::ZZ &a, const NTL::ZZ &b, NTL::ZZ &x,
          NTL::ZZ &y) {
  x = 1;
  y = 0;
  NTL::ZZ x1{0}, y1{1};
  NTL::ZZ a1 = a, b1 = b;
  while (b1 != 0) {
    NTL::ZZ q = a1 / b1;
    std::tie(x, x1) = std::make_tuple(x1, x - q * x1);
    std::tie(y, y1) = std::make_tuple(y1, y - q * y1);
    std::tie(a1, b1) = std::make_tuple(b1, a1 - q * b1);
  }
  g = a1;
}

bool modinv(NTL::ZZ &x, const NTL::ZZ &a, const NTL::ZZ &m) {
  NTL::ZZ g, y;
  xgcd(g, a, m, x, y);
  if (g != 1)
    return false;
  x = (x % m + m) % m;
  return true;
}
