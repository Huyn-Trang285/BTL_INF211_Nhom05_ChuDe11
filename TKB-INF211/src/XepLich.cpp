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

bool XepLich::tronBuoiSang(const TietHoc& t, const LopHocPhan& lop) {
    int cuoi = t.tiet() + lop.soTiet() - 1;
    return cuoi <= TietHoc::TIET_MAX && TietHoc(t.thu(), cuoi).buoiSang();
}

// Xet het cho buoi sang truoc, het moi sang cac tiet con lai.
// Trong moi luot: giu phong vua nhat, chap nhan doi tiet.
bool UuTienPhongPhuHop::timCho(const LopHocPhan& lop, const QuanLyLich& ql,
                               const PhongHoc*& phong,
                               TietHoc& batDau) const {
    const std::vector<const PhongHoc*> phongs = phongUngVien(lop, ql);
    const std::vector<TietHoc> ds = moiTiet();
    for (bool sang : {true, false})
        for (const PhongHoc* p : phongs)
            for (const TietHoc& t : ds)
                if (tronBuoiSang(t, lop) == sang
                    && lop.kiemTraXep(*p, t, ql).empty()) {
                    phong = p;
                    batDau = t;
                    return true;
                }
    return false;
}

// Vong ngoai la TIET: dung buoi GV thich, roi buoi sang, roi ngay GV da day.
bool UuTienGiangVien::timCho(const LopHocPhan& lop, const QuanLyLich& ql,
                             const PhongHoc*& phong, TietHoc& batDau) const {
    const GiangVien& gv = lop.giangVien();
    auto diem = [&](const TietHoc& t) {
        Buoi b = t.buoiSang() ? Buoi::Sang : Buoi::Chieu;
        bool traiBuoi = gv.buoiUuTien() != Buoi::KhongYeuCau
                        && gv.buoiUuTien() != b;
        bool ngayMoi = !ql.giangVienCoLich(gv, t.thu());
        bool khongSang = !tronBuoiSang(t, lop);
        return std::make_tuple(traiBuoi, khongSang, ngayMoi);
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