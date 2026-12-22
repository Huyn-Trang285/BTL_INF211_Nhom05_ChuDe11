#include "TietHoc.h"
#include <algorithm>
#include <stdexcept>

TietHoc::TietHoc(int thu, int tiet) : thu_(thu), tiet_(tiet) {
    if (thu < THU_MIN || thu > THU_MAX || tiet < TIET_MIN || tiet > TIET_MAX)
        throw std::invalid_argument("Tiet hoc khong hop le");
}

bool TietHoc::operator==(const TietHoc& khac) const {
    return thu_ == khac.thu_ && tiet_ == khac.tiet_;
}

bool TietHoc::operator<(const TietHoc& khac) const {
    if (thu_ != khac.thu_) return thu_ < khac.thu_;
    return tiet_ < khac.tiet_;
}

std::string TietHoc::moTa() const {
    return "Thu " + std::to_string(thu_) + " tiet " + std::to_string(tiet_);
}

std::string TietHoc::moTaTrung(const TietHoc& a, int soTietA,
                               const TietHoc& b, int soTietB) {
    if (a.thu_ != b.thu_) return "";
    int tu = std::max(a.tiet_, b.tiet_);
    int den = std::min(a.tiet_ + soTietA, b.tiet_ + soTietB) - 1;
    if (tu > den) return "";
    std::string kq = "Trung thu " + std::to_string(a.thu_);
    if (tu == den) return kq + " tiet " + std::to_string(tu);
    return kq + " tu tiet " + std::to_string(tu) + " den tiet " + std::to_string(den);
}
