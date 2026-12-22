#include "TietHoc.h"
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
