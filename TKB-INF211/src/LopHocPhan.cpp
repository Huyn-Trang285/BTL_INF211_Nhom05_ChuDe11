#include "LopHocPhan.h"
#include <algorithm>
#include <stdexcept>
#include "PhongHoc.h"
#include "QuanLyLich.h"

LopHocPhan::LopHocPhan(const std::string& ma, const std::string& tenMon,
                       int siSo, int soTiet, const GiangVien& gv)
    : ma_(ma), tenMon_(tenMon), siSo_(siSo), soTiet_(soTiet), giangVien_(gv) {
    if (siSo <= 0) throw std::invalid_argument("Si so phai lon hon 0");
    if (soTiet < 1 || soTiet > TietHoc::TIET_CUOI_SANG)
        throw std::invalid_argument("So tiet phai tu 1 den 5");
}

std::vector<std::string> LopHocPhan::kiemTraXep(const PhongHoc& phong,
        const TietHoc& batDau, const QuanLyLich& ql) const {
    std::vector<std::string> loi;
    kiemTraSiSo(loi);                                // quy dinh chung
    if (!kiemTraKhungGio(batDau, loi)) return loi;   // buoc 1
    kiemTraPhong(phong, loi);                        // buoc 2
    kiemTraSucChua(phong, loi);                      // buoc 3
    kiemTraTrungLich(phong, batDau, ql, loi);        // buoc 4
    kiemTraRieng(loi);                               // buoc 5 (hook)
    return loi;
}

void LopHocPhan::kiemTraSiSo(std::vector<std::string>& loi) const {
    if (siSo_ > SI_SO_TOI_DA)
        loi.push_back("QUY DINH: lop " + ma_ + " co " + std::to_string(siSo_)
                      + " SV, lop hoc phan phai duoi "
                      + std::to_string(SI_SO_TOI_DA + 1) + " SV");
}

bool LopHocPhan::kiemTraKhungGio(const TietHoc& batDau,
                                 std::vector<std::string>& loi) const {
    int cuoi = batDau.tiet() + soTiet_ - 1;
    int gioiHan = batDau.buoiSang() ? TietHoc::TIET_CUOI_SANG
                                    : TietHoc::TIET_MAX;
    if (cuoi <= gioiHan) return true;
    loi.push_back("KHUNG GIO: lop " + ma_ + " (" + std::to_string(soTiet_)
                  + " tiet) vuot qua buoi neu bat dau " + batDau.moTa());
    return false;
}

void LopHocPhan::kiemTraPhong(const PhongHoc& phong,
                              std::vector<std::string>& loi) const {
    if (!phong.phuHopVoi(*this))          // da hinh: moi phong tra loi khac
        loi.push_back("SAI LOAI PHONG: lop " + ma_ + " (" + loai()
                      + ") khong xep duoc vao " + phong.loai() + " "
                      + phong.ma());
}

void LopHocPhan::kiemTraSucChua(const PhongHoc& phong,
                                std::vector<std::string>& loi) const {
    if (siSo_ > phong.sucChua())          // da hinh
        loi.push_back("VUOT SUC CHUA: lop " + ma_ + " co "
                      + std::to_string(siSo_) + " SV, phong " + phong.ma()
                      + " chua " + std::to_string(phong.sucChua()));
}

// Thong bao duoc sap xep ma lop de (A,B) va (B,A) cho cung mot chuoi.
static std::string capLop(const std::string& a, const std::string& b) {
    return "lop " + std::min(a, b) + " va lop " + std::max(a, b);
}

void LopHocPhan::kiemTraTrungLich(const PhongHoc& phong, const TietHoc& batDau,
        const QuanLyLich& ql, std::vector<std::string>& loi) const {
    for (const PhanCong& pc : ql.lich()) {
        if (pc.lop == this) continue;
        TietHoc trung;
        if (!pc.giaoNhau(batDau, soTiet_, trung)) continue;
        if (pc.phong == &phong)
            loi.push_back("TRUNG PHONG: " + phong.ma() + ", " + trung.moTa()
                          + ": " + capLop(ma_, pc.lop->ma()));
        if (&pc.lop->giangVien() == &giangVien_)
            loi.push_back("TRUNG GIANG VIEN: " + giangVien_.ten() + ", "
                          + trung.moTa() + ": " + capLop(ma_, pc.lop->ma()));
    }
}

std::string LopHocPhan::dongDuLieu() const {
    return "LOP|" + maLoai() + "|" + ma_ + "|" + tenMon_ + "|"
         + std::to_string(siSo_) + "|" + std::to_string(soTiet_) + "|"
         + giangVien_.ma();
}

LopLyThuyet::LopLyThuyet(const std::string& ma, const std::string& tenMon,
                         int siSo, int soTiet, const GiangVien& gv)
    : LopHocPhan(ma, tenMon, siSo, soTiet, gv) {}

void LopLyThuyet::kiemTraRieng(std::vector<std::string>& loi) const {
    if (soTiet() > TIET_TOI_DA)
        loi.push_back("QUY DINH: lop ly thuyet " + ma()
                      + " khong qua 3 tiet lien tiep");
}

LopThucHanh::LopThucHanh(const std::string& ma, const std::string& tenMon,
        int siSo, int soTiet, const GiangVien& gv, ThietBi thietBi,
        const std::string& chuyenMon)
    : LopLyThuyet(ma, tenMon, siSo, soTiet, gv),
      thietBi_(thietBi), chuyenMon_(chuyenMon) {
    if (thietBi == ThietBi::Khong)
        throw std::invalid_argument("Lop thuc hanh phai can thiet bi");
    if (thietBi == ThietBi::MayChuyenDung && chuyenMon.empty())
        throw std::invalid_argument("Thieu chuyen mon cua phong may");
}

std::string LopThucHanh::loai() const {
    if (thietBi_ == ThietBi::ThiNghiem) return "Thuc hanh thi nghiem";
    if (thietBi_ == ThietBi::MayTinh) return "Thuc hanh may";
    return "Thuc hanh may chuyen dung " + chuyenMon_;
}

void LopThucHanh::kiemTraRieng(std::vector<std::string>& loi) const {
    if (soTiet() < TIET_TOI_THIEU)
        loi.push_back("QUY DINH: buoi thuc hanh " + ma()
                      + " phai tu 2 tiet tro len");
}

std::string LopThucHanh::dongDuLieu() const {
    return LopHocPhan::dongDuLieu() + "|"
         + std::to_string(static_cast<int>(thietBi_)) + "|" + chuyenMon_;
}
