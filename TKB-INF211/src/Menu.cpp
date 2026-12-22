#include "Menu.h"
#include <iostream>
#include "Factory.h"
#include "Nhap.h"
using std::cout;
using std::string;
using std::to_string;
void Menu::hienThi() const {
    cout << "\n===== QUAN LY THOI KHOA BIEU =====\n"
         << "Chien luoc: " << ql_.tenChienLuoc() << "\n"
         << " 1. Them phong hoc\n 2. Them giang vien\n"
         << " 3. Them lop hoc phan\n 4. Xem danh sach\n"
         << " 5. Xep lop vao phong (thu cong)\n"
         << " 6. Xep lop tu dong\n 7. Huy xep lop\n"
         << " 8. Kiem tra xung dot\n 9. TKB theo phong\n"
         << "10. TKB theo giang vien\n11. Doi chien luoc xep\n"
         << "12. Luu du lieu\n13. Nap du lieu\n14. Xoa lop hoc phan\n"
         << " 0. Thoat\n";
}

void Menu::chay() {
    typedef void (Menu::*ChucNang)();
    const ChucNang bang[] = {
        &Menu::themPhong, &Menu::themGiangVien, &Menu::themLop,
        &Menu::xemDanhSach, &Menu::xepThuCong, &Menu::xepTuDong,
        &Menu::huyXep, &Menu::kiemTraXungDot, &Menu::tkbTheoPhong,
        &Menu::tkbTheoGiangVien, &Menu::doiChienLuoc, &Menu::luuDuLieu,
        &Menu::napDuLieu, &Menu::xoaLop};
    while (true) {
        hienThi();
        int chon = 0;
        if (!Nhap::thuSoNguyen("Chon: ", 0, 14, chon)) continue;
        if (chon == 0) break;
        try {
            (this->*bang[chon - 1])();
        } catch (const std::exception& e) {   // loi nghiep vu -> ve menu
            cout << "Loi: " << e.what() << "\n";
        }
    }
}

// In danh sach danh so va cho chon; dung chung cho phong, GV, lop.
template <class T, class MoTa>
static const T* chonTu(const std::vector<std::unique_ptr<T>>& ds,
                       const string& ten, MoTa moTa) {
    if (ds.empty()) {
        cout << "Chua co " << ten << " nao.\n";
        return nullptr;
    }
    for (std::size_t i = 0; i < ds.size(); ++i)
        cout << " " << i + 1 << ". " << moTa(*ds[i]) << "\n";
    cout << " 0. Quay lai\n";
    int n = Nhap::soNguyen("Chon " + ten + ": ", 0,
                           static_cast<int>(ds.size()));
    return n == 0 ? nullptr : ds[n - 1].get();
}

static string moTaPhong(const PhongHoc& p) {
    return p.ma() + " | " + p.loai() + " | suc chua "
         + to_string(p.sucChua()) + p.moTaThietBi();
}
static string moTaLop(const LopHocPhan& l) {
    return l.ma() + " | " + l.tenMon() + " | " + l.loai() + " | "
         + to_string(l.siSo()) + " SV | " + to_string(l.soTiet())
         + " tiet | " + l.giangVien().ten();
}
static string moTaGv(const GiangVien& g) { return g.moTa(); }

const PhongHoc* Menu::chonPhong() const {
    return chonTu(ql_.dsPhong(), "phong", moTaPhong);
}
const GiangVien* Menu::chonGiangVien() const {
    return chonTu(ql_.dsGiangVien(), "giang vien", moTaGv);
}
const LopHocPhan* Menu::chonLop() const {
    return chonTu(ql_.dsLop(), "lop", moTaLop);
}

void Menu::themPhong() {
    cout << " 1. Ly thuyet\n 2. Phong may\n 3. Phong may chuyen dung\n"
         << " 4. Thi nghiem\n 0. Quay lai\n";
    int k = Nhap::soNguyen("Chon loai phong: ", 0, 4);
    if (k == 0) return;
    const char* maLoai[] = {"LT", "PM", "CD", "TN"};
    std::vector<string> o;
    o.push_back(maLoai[k - 1]);
    o.push_back(Nhap::ma("Ma phong: "));
    auto hoiSo = [&](const string& nhac) {
        o.push_back(to_string(Nhap::soNguyen(nhac, 1, 500)));
    };
    hoiSo("So cho ngoi (1-500): ");
    if (k == 2 || k == 3) hoiSo("So may (1-500): ");
    if (k == 3) {
        o.push_back(Nhap::ma("Chuyen mon (vd AI): "));
        hoiSo("So ban quyen phan mem (1-500): ");
    }
    if (k == 4) {
        hoiSo("So ban thi nghiem (1-500): ");
        hoiSo("So nguoi moi ban (1-500): ");
    }
    ql_.themPhong(Factory::taoPhong(o));
    cout << "Da them phong " << o[1] << ".\n";
}

void Menu::themGiangVien() {
    string ma = Nhap::ma("Ma giang vien: ");
    string ten = Nhap::chuoi("Ho ten: ");
    int b = Nhap::soNguyen(
        "Buoi uu tien (0. Khong, 1. Sang, 2. Chieu): ", 0, 2);
    ql_.themGiangVien(std::unique_ptr<GiangVien>(
        new GiangVien(ma, ten, static_cast<Buoi>(b))));
    cout << "Da them giang vien " << ma << ".\n";
}

void Menu::themLop() {
    if (ql_.dsGiangVien().empty()) {
        cout << "Loi: can them giang vien truoc.\n";
        return;
    }
    cout << " 1. Ly thuyet\n 2. Thuc hanh\n 0. Quay lai\n";
    int k = Nhap::soNguyen("Chon loai lop: ", 0, 2);
    if (k == 0) return;
    std::vector<string> o;
    o.push_back(k == 1 ? "LT" : "TH");
    o.push_back(Nhap::ma("Ma lop: "));
    o.push_back(Nhap::chuoi("Ten mon: "));
    o.push_back(to_string(Nhap::soNguyen("Si so (1-500): ", 1, 500)));
    o.push_back(to_string(Nhap::soNguyen("So tiet lien (1-5): ", 1, 5)));
    const GiangVien* gv = chonGiangVien();
    if (!gv) return;
    o.push_back(gv->ma());
    if (k == 2) {
        int tb = Nhap::soNguyen(
            "Can (1. May tinh, 2. May chuyen dung, 3. Thi nghiem): ", 1, 3);
        o.push_back(to_string(tb));
        o.push_back(tb == 2 ? Nhap::ma("Chuyen mon: ") : "");
    }
    ql_.themLop(Factory::taoLop(o, *gv));
    cout << "Da them lop " << o[1] << ".\n";
}

void Menu::xemDanhSach() {
    cout << "--- Phong hoc ---\n";
    for (const auto& p : ql_.dsPhong()) cout << moTaPhong(*p) << "\n";
    cout << "--- Giang vien ---\n";
    for (const auto& g : ql_.dsGiangVien()) cout << g->moTa() << "\n";
    cout << "--- Lop hoc phan ---\n";
    for (const auto& l : ql_.dsLop())
        cout << moTaLop(*l)
             << (ql_.timPhanCong(*l) ? " [da xep]" : " [chua xep]") << "\n";
}

void Menu::xepThuCong() {
    const LopHocPhan* lop = chonLop();
    if (!lop) return;
    if (ql_.timPhanCong(*lop)) {
        cout << "Loi: lop " << lop->ma() << " da duoc xep, hay huy truoc.\n";
        return;
    }
    const PhongHoc* phong = chonPhong();
    if (!phong) return;
    int thu = Nhap::soNguyen("Thu (2-7): ", 2, 7);
    int tiet = Nhap::soNguyen("Tiet bat dau (1-10): ", 1, 10);
    TietHoc bd(thu, tiet);
    std::vector<string> loi = ql_.xep(*lop, *phong, bd);
    if (loi.empty()) {
        cout << "Xep thanh cong.\n";
        return;
    }
    cout << "Khong xep duoc:\n";
    for (const string& s : loi) cout << " - " << s << "\n";
    if (Nhap::soNguyen("Luu nhap de xu ly sau? (1. Co, 0. Khong): ", 0, 1)) {
        ql_.xep(*lop, *phong, bd, true);
        cout << "Da luu nhap (con xung dot).\n";
    }
}

void Menu::xepTuDong() {
    cout << " 1. Xep mot lop\n 2. Xep tat ca lop chua xep\n 0. Quay lai\n";
    int k = Nhap::soNguyen("Chon: ", 0, 2);
    std::vector<const LopHocPhan*> ds;
    if (k == 1) {
        const LopHocPhan* lop = chonLop();
        if (!lop) return;
        if (ql_.timPhanCong(*lop)) {
            cout << "Loi: lop " << lop->ma() << " da duoc xep.\n";
            return;
        }
        ds.push_back(lop);
    } else if (k == 2) {
        for (const auto& l : ql_.dsLop())
            if (!ql_.timPhanCong(*l)) ds.push_back(l.get());
        if (ds.empty()) cout << "Khong con lop chua xep.\n";
    }
    for (const LopHocPhan* lop : ds) {
        if (ql_.xepTuDong(*lop)) {
            const PhanCong* pc = ql_.timPhanCong(*lop);
            cout << "Da xep " << lop->ma() << " -> " << pc->phong->ma()
                 << ", " << pc->batDau.moTa() << "\n";
        } else {
            cout << "Loi: khong tim duoc phong/tiet cho lop " << lop->ma()
                 << ".\n";
        }
    }
}

void Menu::huyXep() {
    const LopHocPhan* lop = chonLop();
    if (!lop) return;
    if (ql_.huyXep(*lop)) cout << "Da huy xep lop " << lop->ma() << ".\n";
    else cout << "Loi: lop " << lop->ma() << " chua duoc xep.\n";
}

void Menu::xoaLop() {
    const LopHocPhan* lop = chonLop();
    if (!lop) return;
    const std::string ma = lop->ma();   // giu lai ma vi lop sap bi huy
    if (!Nhap::soNguyen("Xoa lop " + ma + "? (1. Co, 0. Khong): ", 0, 1))
        return;
    if (ql_.xoaLop(*lop)) cout << "Da xoa lop " << ma << ".\n";
    else cout << "Loi: khong tim thay lop " << ma << ".\n";
}

void Menu::kiemTraXungDot() {
    std::vector<string> ds = ql_.kiemTraXungDot();
    if (ds.empty()) {
        cout << "Khong co xung dot.\n";
        return;
    }
    cout << "Phat hien " << ds.size() << " loi:\n";
    for (const string& s : ds) cout << " - " << s << "\n";
}

void Menu::inLich(const std::vector<PhanCong>& ds) const {
    if (ds.empty()) {
        cout << "Chua co lich.\n";
        return;
    }
    for (const PhanCong& pc : ds) {
        int cuoi = pc.batDau.tiet() + pc.lop->soTiet() - 1;
        cout << "Thu " << pc.batDau.thu() << " | tiet " << pc.batDau.tiet()
             << "-" << cuoi << " | " << pc.lop->ma() << " | "
             << pc.lop->tenMon() << " | " << pc.phong->ma() << " | "
             << pc.lop->giangVien().ten() << "\n";
    }
}

void Menu::tkbTheoPhong() {
    const PhongHoc* p = chonPhong();
    if (p) inLich(ql_.lichTheoPhong(*p));
}

void Menu::tkbTheoGiangVien() {
    const GiangVien* g = chonGiangVien();
    if (g) inLich(ql_.lichTheoGiangVien(*g));
}

void Menu::doiChienLuoc() {
    cout << " 1. Uu tien phong phu hop nhat (buoi sang truoc)\n"
         << " 2. Uu tien lich giang vien (roi den buoi sang)\n"
         << " 0. Quay lai\n";
    int k = Nhap::soNguyen("Chon chien luoc: ", 0, 2);
    if (k == 1)
        ql_.doiChienLuoc(std::unique_ptr<XepLich>(new UuTienPhongPhuHop()));
    else if (k == 2)
        ql_.doiChienLuoc(std::unique_ptr<XepLich>(new UuTienGiangVien()));
    if (k != 0) cout << "Dang dung: " << ql_.tenChienLuoc() << "\n";
}

void Menu::luuDuLieu() {
    ql_.luu(tep_);
    cout << "Da luu vao " << tep_ << "\n";
}

void Menu::napDuLieu() {
    ql_.nap(tep_);
    cout << "Da nap du lieu tu " << tep_ << "\n";
}
