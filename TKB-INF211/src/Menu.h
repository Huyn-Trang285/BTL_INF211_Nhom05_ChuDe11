#ifndef MENU_H
#define MENU_H
#include <string>
#include "QuanLyLich.h"

// Giao dien dong lenh: moi chuc nang la mot ham rieng.
class Menu {
public:
    Menu(QuanLyLich& ql, const std::string& tep) : ql_(ql), tep_(tep) {}
    void chay();

private:
    void hienThi() const;
    void themPhong();
    void themGiangVien();
    void themLop();
    void xemDanhSach();
    void xepThuCong();
    void xepTuDong();
    void huyXep();
    void kiemTraXungDot();
    void tkbTheoPhong();
    void tkbTheoGiangVien();
    void doiChienLuoc();
    void luuDuLieu();
    void napDuLieu();
    void xoaLop();

    // Hien danh sach danh so; tra nullptr neu chon 0.
    const PhongHoc* chonPhong() const;
    const GiangVien* chonGiangVien() const;
    const LopHocPhan* chonLop() const;
    void inLich(const std::vector<PhanCong>& ds) const;

    QuanLyLich& ql_;
    std::string tep_;
};

#endif
