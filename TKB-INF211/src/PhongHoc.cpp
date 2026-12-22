#include "PhongHoc.h"
#include <algorithm>
#include <stdexcept>

PhongHoc::PhongHoc(const std::string& ma, int soCho)
    : soCho_(soCho), ma_(ma) {
    if (soCho <= 0) throw std::invalid_argument("So cho phai lon hon 0");
}

std::string PhongHoc::dongDuLieu() const {
    return "PHONG|" + maLoai() + "|" + ma_ + "|" + std::to_string(soCho_);
}

PhongLyThuyet::PhongLyThuyet(const std::string& ma, int soCho)
    : PhongHoc(ma, soCho) {}

bool PhongLyThuyet::phuHopVoi(const LopHocPhan& lop) const {
    return lop.thietBiCan() == ThietBi::Khong;
}

PhongMay::PhongMay(const std::string& ma, int soCho, int soMay)
    : PhongLyThuyet(ma, soCho), soMay_(soMay) {
    if (soMay <= 0) throw std::invalid_argument("So may phai lon hon 0");
}

int PhongMay::sucChua() const {
    return std::min(PhongLyThuyet::sucChua(), soMay_);
}

std::string PhongMay::moTaThietBi() const {
    return " | so may: " + std::to_string(soMay_);
}

// Nhan moi lop cha nhan duoc, them lop can may tinh.
bool PhongMay::phuHopVoi(const LopHocPhan& lop) const {
    return lop.thietBiCan() == ThietBi::MayTinh
        || PhongLyThuyet::phuHopVoi(lop);
}

std::string PhongMay::dongDuLieu() const {
    return PhongLyThuyet::dongDuLieu() + "|" + std::to_string(soMay_);
}

PhongMayChuyenDung::PhongMayChuyenDung(const std::string& ma, int soCho,
        int soMay, const std::string& chuyenMon, int soBanQuyen)
    : PhongMay(ma, soCho, soMay), chuyenMon_(chuyenMon),
      soBanQuyen_(soBanQuyen) {
    if (soBanQuyen <= 0)
        throw std::invalid_argument("So ban quyen phai lon hon 0");
    if (chuyenMon.empty())
        throw std::invalid_argument("Thieu chuyen mon");
}

int PhongMayChuyenDung::sucChua() const {
    return std::min(PhongMay::sucChua(), soBanQuyen_);
}

bool PhongMayChuyenDung::phuHopVoi(const LopHocPhan& lop) const {
    bool dungChuyenMon = lop.thietBiCan() == ThietBi::MayChuyenDung
                         && lop.chuyenMon() == chuyenMon_;
    return dungChuyenMon || PhongMay::phuHopVoi(lop);
}

std::string PhongMayChuyenDung::loai() const {
    return "Phong may chuyen dung " + chuyenMon_;
}

std::string PhongMayChuyenDung::moTaThietBi() const {
    return PhongMay::moTaThietBi()
         + " | ban quyen: " + std::to_string(soBanQuyen_);
}

std::string PhongMayChuyenDung::dongDuLieu() const {
    return PhongMay::dongDuLieu() + "|" + chuyenMon_ + "|"
         + std::to_string(soBanQuyen_);
}

PhongThiNghiem::PhongThiNghiem(const std::string& ma, int soCho, int soBan,
                               int nguoiMoiBan)
    : PhongHoc(ma, soCho), soBan_(soBan), nguoiMoiBan_(nguoiMoiBan) {
    if (soBan <= 0 || nguoiMoiBan <= 0)
        throw std::invalid_argument("So ban va so nguoi phai lon hon 0");
}

int PhongThiNghiem::sucChua() const {
    return std::min(PhongHoc::sucChua(), soBan_ * nguoiMoiBan_);
}

bool PhongThiNghiem::phuHopVoi(const LopHocPhan& lop) const {
    return lop.thietBiCan() == ThietBi::ThiNghiem;
}

std::string PhongThiNghiem::moTaThietBi() const {
    return " | so ban: " + std::to_string(soBan_);
}

std::string PhongThiNghiem::dongDuLieu() const {
    return PhongHoc::dongDuLieu() + "|" + std::to_string(soBan_) + "|"
         + std::to_string(nguoiMoiBan_);
}


