
// File: include/TietHoc.h
#ifndef TIETHOC_H
#define TIETHOC_H

class TietHoc {
private:
    int thu;         // 2 -> 7
    int tietBatDau;  // 1 -> 12
    int soTiet;      // 1 -> 4
public:
    TietHoc(int t = 2, int tbd = 1, int st = 2) 
        : thu(t), tietBatDau(tbd), soTiet(st) {}

    int getThu() const { return thu; }
    int getTietKetThuc() const { return tietBatDau + soTiet - 1; }

    // N?p ch?ng operator==: Hai ti?t trùng nhau khi cùng th? và giao nhau kho?ng ti?t
    bool operator==(const TietHoc& other) const {
        if (thu != other.thu) return false;
        return !(getTietKetThuc() < other.tietBatDau || other.getTietKetThuc() < tietBatDau);
    }

    // N?p ch?ng operator<: S?p x?p theo Th? r?i d?n Ti?t b?t d?u
    bool operator<(const TietHoc& other) const {
        if (thu != other.thu) return thu < other.thu;
        return tietBatDau < other.tietBatDau;
    }
};

// Module ki?m tra phát hi?n 3 lo?i xung d?t
#include "LopHocPhan.h"

class KiemTraXungDot {
public:
    // 1. Trùng phòng trùng ti?t
    static bool trungPhongTrungTiet(const LopHocPhan& l1, const LopHocPhan& l2) {
        if (l1.getMaPhong().empty() || l2.getMaPhong().empty()) return false;
        return (l1.getMaPhong() == l2.getMaPhong()) && (l1.getTietHoc() == l2.getTietHoc());
    }

    // 2. Trùng gi?ng viên trùng ti?t
    static bool trungGiangVienTrungTiet(const LopHocPhan& l1, const LopHocPhan& l2) {
        return (l1.getGiangVien().getMaGV() == l2.getGiangVien().getMaGV()) && 
               (l1.getTietHoc() == l2.getTietHoc());
    }

    // 3. Vu?t s?c ch?a
    static bool vuotSucChua(const PhongHoc& phong, const LopHocPhan& lhp) {
        return phong.sucChua() < lhp.getSoSinhVien();
    }
};
#endif

