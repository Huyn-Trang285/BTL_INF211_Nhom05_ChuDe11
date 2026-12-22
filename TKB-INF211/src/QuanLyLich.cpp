#include "QuanLyLich.h"
#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>
#include "Factory.h"

bool PhanCong::giaoNhau(const TietHoc& bd, int soTiet, TietHoc& trung) const {
    for (int i = 0; i < soTiet && bd.tiet() + i <= TietHoc::TIET_MAX; ++i) {
        TietHoc a(bd.thu(), bd.tiet() + i);
        for (int j = 0; j < lop->soTiet()
                        && batDau.tiet() + j <= TietHoc::TIET_MAX; ++j)
            if (a == TietHoc(batDau.thu(), batDau.tiet() + j)) {
                trung = a;
                return true;
            }
    }
    return false;
}

QuanLyLich::QuanLyLich() : chienLuoc_(new UuTienPhongPhuHop()) {}

// Tim theo ma trong vector<unique_ptr<T>> (dung chung cho 3 danh sach).
template <class T>
static const T* timTheoMa(const std::vector<std::unique_ptr<T>>& ds,
                          const std::string& ma) {
    for (const auto& x : ds)
        if (x->ma() == ma) return x.get();
    return nullptr;
}

const PhongHoc* QuanLyLich::timPhong(const std::string& ma) const {
    return timTheoMa(phong_, ma);
}
const GiangVien* QuanLyLich::timGiangVien(const std::string& ma) const {
    return timTheoMa(giangVien_, ma);
}
const LopHocPhan* QuanLyLich::timLop(const std::string& ma) const {
    return timTheoMa(lop_, ma);
}

void QuanLyLich::themPhong(std::unique_ptr<PhongHoc> p) {
    if (timPhong(p->ma()))
        throw std::runtime_error("Ma phong da ton tai: " + p->ma());
    phong_.push_back(std::move(p));
}

void QuanLyLich::themGiangVien(std::unique_ptr<GiangVien> gv) {
    if (timGiangVien(gv->ma()))
        throw std::runtime_error("Ma giang vien da ton tai: " + gv->ma());
    giangVien_.push_back(std::move(gv));
}

void QuanLyLich::themLop(std::unique_ptr<LopHocPhan> lop) {
    if (timLop(lop->ma()))
        throw std::runtime_error("Ma lop da ton tai: " + lop->ma());
    lop_.push_back(std::move(lop));
}

const PhanCong* QuanLyLich::timPhanCong(const LopHocPhan& lop) const {
    for (const PhanCong& pc : lich_)
        if (pc.lop == &lop) return &pc;
    return nullptr;
}

std::vector<std::string> QuanLyLich::xep(const LopHocPhan& lop,
        const PhongHoc& phong, const TietHoc& batDau, bool chapNhanLoi) {
    if (timPhanCong(lop))
        throw std::runtime_error("Lop " + lop.ma()
                                 + " da duoc xep, hay huy truoc");
    if (batDau.tiet() + lop.soTiet() - 1 > TietHoc::TIET_MAX)
        throw std::runtime_error("Buoi hoc vuot qua tiet 10");
    std::vector<std::string> loi = lop.kiemTraXep(phong, batDau, *this);
    if (loi.empty() || chapNhanLoi)
        lich_.push_back(PhanCong{&lop, &phong, batDau});
    return loi;
}

bool QuanLyLich::xepTuDong(const LopHocPhan& lop) {
    if (timPhanCong(lop)) return false;
    const PhongHoc* phong = nullptr;
    TietHoc batDau;
    if (!chienLuoc_->timCho(lop, *this, phong, batDau)) return false;
    lich_.push_back(PhanCong{&lop, phong, batDau});
    return true;
}

bool QuanLyLich::huyXep(const LopHocPhan& lop) {
    for (auto it = lich_.begin(); it != lich_.end(); ++it)
        if (it->lop == &lop) {
            lich_.erase(it);
            return true;
        }
    return false;
}

bool QuanLyLich::xoaLop(const LopHocPhan& lop) {
    auto it = std::find_if(lop_.begin(), lop_.end(),
        [&](const std::unique_ptr<LopHocPhan>& x) { return x.get() == &lop; });
    if (it == lop_.end()) return false;
    huyXep(lop);      // go lich truoc, vi PhanCong dang giu con tro toi lop
    lop_.erase(it);   // unique_ptr tu giai phong doi tuong lop
    return true;
}

std::vector<std::string> QuanLyLich::kiemTraXungDot() const {
    std::set<std::string> tatCa;          // set: bo thong bao trung nhau
    for (const PhanCong& pc : lich_)
        for (const std::string& s :
             pc.lop->kiemTraXep(*pc.phong, pc.batDau, *this))
            tatCa.insert(s);
    return std::vector<std::string>(tatCa.begin(), tatCa.end());
}

static void sapTheoTiet(std::vector<PhanCong>& ds) {
    std::stable_sort(ds.begin(), ds.end(),
        [](const PhanCong& a, const PhanCong& b) {
            return a.batDau < b.batDau;    // dung TietHoc::operator<
        });
}

std::vector<PhanCong> QuanLyLich::lichTheoPhong(const PhongHoc& p) const {
    std::vector<PhanCong> kq;
    for (const PhanCong& pc : lich_)
        if (pc.phong == &p) kq.push_back(pc);
    sapTheoTiet(kq);
    return kq;
}

std::vector<PhanCong> QuanLyLich::lichTheoGiangVien(const GiangVien& g) const {
    std::vector<PhanCong> kq;
    for (const PhanCong& pc : lich_)
        if (&pc.lop->giangVien() == &g) kq.push_back(pc);
    sapTheoTiet(kq);
    return kq;
}

bool QuanLyLich::giangVienCoLich(const GiangVien& gv, int thu) const {
    for (const PhanCong& pc : lich_)
        if (&pc.lop->giangVien() == &gv && pc.batDau.thu() == thu)
            return true;
    return false;
}

void QuanLyLich::doiChienLuoc(std::unique_ptr<XepLich> moi) {
    if (moi) chienLuoc_ = std::move(moi);
}

void QuanLyLich::luu(const std::string& duongDan) const {
    std::ofstream f(duongDan.c_str());
    if (!f) throw std::runtime_error("Khong ghi duoc tep " + duongDan);
    for (const auto& g : giangVien_) f << g->dongDuLieu() << '\n';
    for (const auto& p : phong_) f << p->dongDuLieu() << '\n';
    for (const auto& l : lop_) f << l->dongDuLieu() << '\n';
    for (const PhanCong& pc : lich_)
        f << "LICH|" << pc.lop->ma() << '|' << pc.phong->ma() << '|'
          << pc.batDau.thu() << '|' << pc.batDau.tiet() << '\n';
    if (!f) throw std::runtime_error("Loi khi ghi tep " + duongDan);
}

void QuanLyLich::nap(const std::string& duongDan) {
    std::ifstream f(duongDan.c_str());
    if (!f) throw std::runtime_error("Khong mo duoc tep " + duongDan);
    QuanLyLich tam;                      // nap vao ban tam truoc
    std::string dong;
    int stt = 0;
    while (std::getline(f, dong)) {
        ++stt;
        if (!dong.empty() && dong.back() == '\r') dong.pop_back();
        if (dong.empty() || dong[0] == '#') continue;
        try {
            tam.docDong(dong);
        } catch (const std::exception& e) {
            throw std::runtime_error("Tep du lieu, dong "
                + std::to_string(stt) + ": " + e.what());
        }
    }
    phong_.swap(tam.phong_);
    giangVien_.swap(tam.giangVien_);
    lop_.swap(tam.lop_);
    lich_.swap(tam.lich_);
}

void QuanLyLich::docDong(const std::string& dong) {
    std::vector<std::string> o;
    std::stringstream ss(dong);
    std::string s;
    while (std::getline(ss, s, '|')) o.push_back(s);

    if (o.size() >= 4 && o[0] == "GV") {
        int b = Factory::sangSo(o[3], 0, 2);
        themGiangVien(std::unique_ptr<GiangVien>(
            new GiangVien(o[1], o[2], static_cast<Buoi>(b))));
    } else if (o.size() >= 4 && o[0] == "PHONG") {
        themPhong(Factory::taoPhong(
            std::vector<std::string>(o.begin() + 1, o.end())));
    } else if (o.size() >= 7 && o[0] == "LOP") {
        const GiangVien* gv = timGiangVien(o[6]);
        if (!gv) throw std::runtime_error("Khong co giang vien " + o[6]);
        themLop(Factory::taoLop(
            std::vector<std::string>(o.begin() + 1, o.end()), *gv));
    } else if (o.size() == 5 && o[0] == "LICH") {
        const LopHocPhan* lop = timLop(o[1]);
        const PhongHoc* p = timPhong(o[2]);
        if (!lop || !p) throw std::runtime_error("Sai ma lop hoac ma phong");
        TietHoc t(Factory::sangSo(o[3], 2, 7), Factory::sangSo(o[4], 1, 10));
        xep(*lop, *p, t, true);   // nap ca lich loi de con kiem tra duoc
    } else {
        throw std::runtime_error("Dong khong dung dinh dang");
    }
}
