#include "XepLich.h"
#include <algorithm>
#include <tuple>
#include "PhongHoc.h"
#include "QuanLyLich.h"

std::vector<const PhongHoc*> XepLich::phongUngVien(const LopHocPhan& lop,
                                                   const QuanLyLich& ql) {
    std::vector<const PhongHoc*> ds;
    for (const auto& p : ql.dsPhong())
        if (p->phuHopVoi(lop) && p->sucChua() >= lop.siSo())
            ds.push_back(p.get());
    std::stable_sort(ds.begin(), ds.end(),
        [](const PhongHoc* a, const PhongHoc* b) {
            return std::make_tuple(a->mucChuyenBiet(), a->sucChua())
                 < std::make_tuple(b->mucChuyenBiet(), b->sucChua());
        });
    return ds;
}

std::vector<TietHoc> XepLich::moiTiet() {
    std::vector<TietHoc> ds;
    for (int thu = TietHoc::THU_MIN; thu <= TietHoc::THU_MAX; ++thu)
        for (int t = TietHoc::TIET_MIN; t <= TietHoc::TIET_MAX; ++t)
            ds.push_back(TietHoc(thu, t));
    return ds;
}

// Vong ngoai la PHONG: giu phong vua nhat, chap nhan doi tiet.
bool UuTienPhongPhuHop::timCho(const LopHocPhan& lop, const QuanLyLich& ql,
                               const PhongHoc*& phong,
                               TietHoc& batDau) const {
    for (const PhongHoc* p : phongUngVien(lop, ql))
        for (const TietHoc& t : moiTiet())
            if (lop.kiemTraXep(*p, t, ql).empty()) {
                phong = p;
                batDau = t;
                return true;
            }
    return false;
}

// Vong ngoai la TIET: dung buoi GV thich, don vao ngay GV da day.
bool UuTienLichGiangVien::timCho(const LopHocPhan& lop, const QuanLyLich& ql,
                             const PhongHoc*& phong, TietHoc& batDau) const {
    const GiangVien& gv = lop.giangVien();
    auto diem = [&](const TietHoc& t) {
        Buoi b = t.buoiSang() ? Buoi::Sang : Buoi::Chieu;
        bool traiBuoi = gv.buoiUuTien() != Buoi::KhongYeuCau
                        && gv.buoiUuTien() != b;
        bool ngayMoi = !ql.giangVienCoLich(gv, t.thu());
        return std::make_tuple(traiBuoi, ngayMoi);
    };
    std::vector<TietHoc> ds = moiTiet();
    std::stable_sort(ds.begin(), ds.end(),
        [&](const TietHoc& a, const TietHoc& b) { return diem(a) < diem(b); });
    std::vector<const PhongHoc*> phongs = phongUngVien(lop, ql);
    for (const TietHoc& t : ds)
        for (const PhongHoc* p : phongs)
            if (lop.kiemTraXep(*p, t, ql).empty()) {
                phong = p;
                batDau = t;
                return true;
            }
    return false;
}
