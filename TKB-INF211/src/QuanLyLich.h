#ifndef QUAN_LY_LICH_H
#define QUAN_LY_LICH_H
#include <memory>
#include <string>
#include <vector>
#include "PhongHoc.h"
#include "XepLich.h"

struct PhanCong {
    const LopHocPhan* lop;
    const PhongHoc* phong;
    TietHoc batDau;
    // Co tiet chung voi khoang [bd, bd+soTiet)? Tra tiet trung dau tien.
    bool giaoNhau(const TietHoc& bd, int soTiet, TietHoc& trung) const;
};

class QuanLyLich {
public:
    QuanLyLich();

    void themPhong(std::unique_ptr<PhongHoc> p);
    void themGiangVien(std::unique_ptr<GiangVien> gv);
    void themLop(std::unique_ptr<LopHocPhan> lop);

    const PhongHoc* timPhong(const std::string& ma) const;
    const GiangVien* timGiangVien(const std::string& ma) const;
    const LopHocPhan* timLop(const std::string& ma) const;
    const PhanCong* timPhanCong(const LopHocPhan& lop) const;

    const std::vector<std::unique_ptr<PhongHoc>>& dsPhong() const {
        return phong_;
    }
    const std::vector<std::unique_ptr<GiangVien>>& dsGiangVien() const {
        return giangVien_;
    }
    const std::vector<std::unique_ptr<LopHocPhan>>& dsLop() const {
        return lop_;
    }
    const std::vector<PhanCong>& lich() const { return lich_; }

    // Xep thu cong. chapNhanLoi = true de luu nhap du con xung dot.
    std::vector<std::string> xep(const LopHocPhan& lop, const PhongHoc& phong,
                                 const TietHoc& batDau,
                                 bool chapNhanLoi = false);
    bool xepTuDong(const LopHocPhan& lop);
    bool huyXep(const LopHocPhan& lop);
    bool xoaLop(const LopHocPhan& lop);   // go lich roi moi xoa
    std::vector<std::string> kiemTraXungDot() const;

    std::vector<PhanCong> lichTheoPhong(const PhongHoc& p) const;
    std::vector<PhanCong> lichTheoGiangVien(const GiangVien& gv) const;
    bool giangVienCoLich(const GiangVien& gv, int thu) const;

    void doiChienLuoc(std::unique_ptr<XepLich> moi);
    std::string tenChienLuoc() const { return chienLuoc_->ten(); }

    void luu(const std::string& duongDan) const;
    void nap(const std::string& duongDan);   // loi thi giu nguyen du lieu cu

private:
    void docDong(const std::string& dong);

    std::vector<std::unique_ptr<PhongHoc>> phong_;
    std::vector<std::unique_ptr<GiangVien>> giangVien_;
    std::vector<std::unique_ptr<LopHocPhan>> lop_;
    std::vector<PhanCong> lich_;
    std::unique_ptr<XepLich> chienLuoc_;
};

#endif
