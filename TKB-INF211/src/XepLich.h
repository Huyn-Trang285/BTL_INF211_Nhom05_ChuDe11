#ifndef XEP_LICH_H
#define XEP_LICH_H
#include <string>
#include <vector>
#include "TietHoc.h"

class LopHocPhan;
class PhongHoc;
class QuanLyLich;

// STRATEGY: giao dien chung cho cac cach xep lich.
class XepLich {
public:
    virtual ~XepLich() = default;
    virtual std::string ten() const = 0;
    // Tim phong va tiet bat dau khong gay xung dot; false neu het cho.
    virtual bool timCho(const LopHocPhan& lop, const QuanLyLich& ql,
                        const PhongHoc*& phong, TietHoc& batDau) const = 0;

protected:
    // Phong dung loai, du cho; phong "vua van" nhat dung truoc.
    static std::vector<const PhongHoc*> phongUngVien(const LopHocPhan& lop,
                                                     const QuanLyLich& ql);
    static std::vector<TietHoc> moiTiet();
    // true neu CA buoi hoc (tiet dau den tiet cuoi) nam trong buoi sang.
    static bool tronBuoiSang(const TietHoc& t, const LopHocPhan& lop);
};

class UuTienPhongPhuHop : public XepLich {
public:
    std::string ten() const override { return "Uu tien phong phu hop nhat"; }
    bool timCho(const LopHocPhan& lop, const QuanLyLich& ql,
                const PhongHoc*& phong, TietHoc& batDau) const override;
};

class UuTienGiangVien : public XepLich {
public:
    std::string ten() const override { return "Uu tien lich giang vien"; }
    bool timCho(const LopHocPhan& lop, const QuanLyLich& ql,
                const PhongHoc*& phong, TietHoc& batDau) const override;
};

#endif