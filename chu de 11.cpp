// File: include/PhongHocSubclasses.h
#ifndef PHONGHOC_SUBCLASSES_H
#define PHONGHOC_SUBCLASSES_H
#include "PhongHoc.h"
#include <algorithm>

// Mức 2: PhongLyThuyet
class PhongLyThuyet : public PhongHoc {
protected:
    bool coMayChieu;
public:
    PhongLyThuyet(std::string ma, std::string ten, int sc, bool mc = true)
        : PhongHoc(ma, ten, sc), coMayChieu(mc) {}
    int sucChua() const override { return sucChuaGoc; }
    bool phuHopVoi(const LopHocPhan& lhp) const override;
};

// Mức 3: PhongMay (Kế thừa PhongLyThuyet)
class PhongMay : public PhongLyThuyet {
protected:
    int soMayTinh;
public:
    PhongMay(std::string ma, std::string ten, int sc, int smt)
        : PhongLyThuyet(ma, ten, sc, true), soMayTinh(smt) {}
    int sucChua() const override { return std::min(sucChuaGoc, soMayTinh); }
    bool phuHopVoi(const LopHocPhan& lhp) const override;
};

// Mức 4: PhongMayChuyenDung (Kế thừa PhongMay)
class PhongMayChuyenDung : public PhongMay {
private:
    std::string loaiGPU;
public:
    PhongMayChuyenDung(std::string ma, std::string ten, int sc, int smt, std::string gpu)
        : PhongMay(ma, ten, sc, smt), loaiGPU(gpu) {}
    int sucChua() const override { return std::min(sucChuaGoc, soMayTinh); }
    bool phuHopVoi(const LopHocPhan& lhp) const override;
};

// Mức 2 (Nhánh 2): PhongThiNghiem
class PhongThiNghiem : public PhongHoc {
private:
    std::string chuyenNganh;
public:
    PhongThiNghiem(std::string ma, std::string ten, int sc, std::string cn)
        : PhongHoc(ma, ten, sc), chuyenNganh(cn) {}
    int sucChua() const override { return (int)(sucChuaGoc * 0.8); } // Quy tắc giới hạn an toàn
    bool phuHopVoi(const LopHocPhan& lhp) const override;
};

// Lớp GiangVien
class GiangVien {
private:
    std::string maGV;
    std::string hoTen;
public:
    GiangVien(std::string ma = "", std::string ten = "") : maGV(ma), hoTen(ten) {}
    std::string getMaGV() const { return maGV; }
    std::string getHoTen() const { return hoTen; }
};
#endif
