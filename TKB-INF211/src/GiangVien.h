#ifndef GIANG_VIEN_H
#define GIANG_VIEN_H
#include <string>

enum class Buoi { KhongYeuCau = 0, Sang = 1, Chieu = 2 };

class GiangVien {
public:
    GiangVien(const std::string& ma, const std::string& ten, Buoi uaThich);
    const std::string& ma() const { return ma_; }
    const std::string& ten() const { return ten_; }
    Buoi buoiUuTien() const { return buoiUuTien_; }
    std::string moTa() const;
    std::string dongDuLieu() const;

private:
    std::string ma_;
    std::string ten_;
    Buoi buoiUuTien_;
};

#endif
