#include "GiangVien.h"

GiangVien::GiangVien(const std::string& ma, const std::string& ten,
                     Buoi uaThich)
    : ma_(ma), ten_(ten), buoiUuTien_(uaThich) {}

std::string GiangVien::moTa() const {
    const char* b[] = {"khong yeu cau", "sang", "chieu"};
    return ma_ + " - " + ten_ + " (uu tien: "
         + b[static_cast<int>(buoiUuTien_)] + ")";
}

std::string GiangVien::dongDuLieu() const {
    return "GV|" + ma_ + "|" + ten_ + "|"
         + std::to_string(static_cast<int>(buoiUuTien_));
}
