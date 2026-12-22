#ifndef LOP_HOC_PHAN_H
#define LOP_HOC_PHAN_H
#include <string>
#include <vector>
#include "GiangVien.h"
#include "TietHoc.h"

class PhongHoc;
class QuanLyLich;

// Loai thiet bi ma lop can, phong dua vao day de tra loi phuHopVoi().
enum class ThietBi { Khong = 0, MayTinh = 1, MayChuyenDung = 2, ThiNghiem = 3 };

class LopHocPhan {
public:
    static const int SI_SO_TOI_DA = 44;   // quy dinh: duoi 45 SV

    LopHocPhan(const std::string& ma, const std::string& tenMon, int siSo,
               int soTiet, const GiangVien& gv);
    virtual ~LopHocPhan() = default;
    LopHocPhan(const LopHocPhan&) = delete;
    LopHocPhan& operator=(const LopHocPhan&) = delete;

    // TEMPLATE METHOD: khung kiem tra co dinh, tra ve danh sach loi.
    std::vector<std::string> kiemTraXep(const PhongHoc& phong,
                                        const TietHoc& batDau,
                                        const QuanLyLich& ql) const;

    virtual ThietBi thietBiCan() const = 0;
    virtual std::string chuyenMon() const { return ""; }
    virtual std::string loai() const = 0;
    virtual std::string maLoai() const = 0;
    virtual std::string dongDuLieu() const;

    const std::string& ma() const { return ma_; }
    const std::string& tenMon() const { return tenMon_; }
    int siSo() const { return siSo_; }
    int soTiet() const { return soTiet_; }
    const GiangVien& giangVien() const { return giangVien_; }

protected:
    // Buoc rieng (hook) cua template method.
    virtual void kiemTraRieng(std::vector<std::string>& loi) const = 0;

private:
    void kiemTraSiSo(std::vector<std::string>& loi) const;
    bool kiemTraKhungGio(const TietHoc& batDau,
                         std::vector<std::string>& loi) const;
    void kiemTraPhong(const PhongHoc& phong,
                      std::vector<std::string>& loi) const;
    void kiemTraSucChua(const PhongHoc& phong,
                        std::vector<std::string>& loi) const;
    void kiemTraTrungLich(const PhongHoc& phong, const TietHoc& batDau,
                          const QuanLyLich& ql,
                          std::vector<std::string>& loi) const;

    std::string ma_;
    std::string tenMon_;
    int siSo_;
    int soTiet_;
    const GiangVien& giangVien_;   // ket hop: lop khong so huu giang vien
};

class LopLyThuyet : public LopHocPhan {
public:
    static const int TIET_TOI_DA = 3;
    LopLyThuyet(const std::string& ma, const std::string& tenMon, int siSo,
                int soTiet, const GiangVien& gv);
    ThietBi thietBiCan() const override { return ThietBi::Khong; }
    std::string loai() const override { return "Ly thuyet"; }
    std::string maLoai() const override { return "LT"; }

protected:
    void kiemTraRieng(std::vector<std::string>& loi) const override;
};

class LopThucHanh : public LopLyThuyet {
public:
    static const int TIET_TOI_THIEU = 2;
    LopThucHanh(const std::string& ma, const std::string& tenMon, int siSo,
                int soTiet, const GiangVien& gv, ThietBi thietBi,
                const std::string& chuyenMon);
    ThietBi thietBiCan() const override { return thietBi_; }
    std::string chuyenMon() const override { return chuyenMon_; }
    std::string loai() const override;
    std::string maLoai() const override { return "TH"; }
    std::string dongDuLieu() const override;

protected:
    void kiemTraRieng(std::vector<std::string>& loi) const override;

private:
    ThietBi thietBi_;
    std::string chuyenMon_;
};

#endif
