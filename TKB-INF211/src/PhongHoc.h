#ifndef PHONG_HOC_H
#define PHONG_HOC_H
#include <string>
#include "LopHocPhan.h"

class PhongHoc {
public:
    PhongHoc(const std::string& ma, int soCho);
    virtual ~PhongHoc() = default;
    PhongHoc(const PhongHoc&) = delete;
    PhongHoc& operator=(const PhongHoc&) = delete;

    const std::string& ma() const { return ma_; }
    virtual int sucChua() const { return soCho_; }
    virtual bool phuHopVoi(const LopHocPhan& lop) const = 0;
    virtual int mucChuyenBiet() const = 0;   // cang lon cang "quy"
    virtual std::string loai() const = 0;
    virtual std::string maLoai() const = 0;
    virtual std::string dongDuLieu() const;
    // Thong tin thiet bi (so may, ban quyen, so ban); mac dinh khong co.
    virtual std::string moTaThietBi() const { return ""; }

protected:
    int soCho_;

private:
    std::string ma_;
};

class PhongLyThuyet : public PhongHoc {
public:
    PhongLyThuyet(const std::string& ma, int soCho);
    bool phuHopVoi(const LopHocPhan& lop) const override;
    int mucChuyenBiet() const override { return 0; }
    std::string loai() const override { return "Phong ly thuyet"; }
    std::string maLoai() const override { return "LT"; }
};

class PhongMay : public PhongLyThuyet {
public:
    PhongMay(const std::string& ma, int soCho, int soMay);
    int sucChua() const override;
    bool phuHopVoi(const LopHocPhan& lop) const override;
    int mucChuyenBiet() const override { return 1; }
    std::string loai() const override { return "Phong may"; }
    std::string maLoai() const override { return "PM"; }
    std::string moTaThietBi() const override;
    std::string dongDuLieu() const override;

private:
    int soMay_;
};

class PhongMayChuyenDung : public PhongMay {
public:
    PhongMayChuyenDung(const std::string& ma, int soCho, int soMay,
                       const std::string& chuyenMon, int soBanQuyen);
    int sucChua() const override;
    bool phuHopVoi(const LopHocPhan& lop) const override;
    int mucChuyenBiet() const override { return 2; }
    std::string loai() const override;
    std::string maLoai() const override { return "CD"; }
    std::string moTaThietBi() const override;
    std::string dongDuLieu() const override;

private:
    std::string chuyenMon_;
    int soBanQuyen_;
};

class PhongThiNghiem : public PhongHoc {
public:
    PhongThiNghiem(const std::string& ma, int soCho, int soBan,
                   int nguoiMoiBan);
    int sucChua() const override;
    bool phuHopVoi(const LopHocPhan& lop) const override;
    int mucChuyenBiet() const override { return 1; }
    std::string loai() const override { return "Phong thi nghiem"; }
    std::string maLoai() const override { return "TN"; }
    std::string moTaThietBi() const override;
    std::string dongDuLieu() const override;

private:
    int soBan_;
    int nguoiMoiBan_;
};

#endif



