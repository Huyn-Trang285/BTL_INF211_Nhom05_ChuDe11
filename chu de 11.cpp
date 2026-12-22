// File: include/QuanLyLich.h
#ifndef QUANLYLICH_H
#define QUANLYLICH_H
#include <vector>
#include <memory>
#include <limits>
#include "PhongHoc.h"
#include "LopHocPhan.h"
#include "XepLich.h"

class QuanLyLich {
private:
    std::vector<std::unique_ptr<PhongHoc>> dsPhong;
    std::vector<std::unique_ptr<LopHocPhan>> dsLop;
    std::unique_ptr<XepLichStrategy> chienLuocXep;

public:
    QuanLyLich() {
        chienLuocXep = std::make_unique<UuTienPhongPhuHop>();
    }

    void setChienLuoc(std::unique_ptr<XepLichStrategy> st) {
        chienLuocXep = std::move(st);
    }

    void themPhong(std::unique_ptr<PhongHoc> p) { dsPhong.push_back(std::move(p)); }
    void themLop(std::unique_ptr<LopHocPhan> l) { dsLop.push_back(std::move(l)); }

    void thucHienXepLich() {
        std::cout << "\n=== TIEN HANH XEP LICH (Strategy: " 
                  << chienLuocXep->getTenChienLuoc() << ") ===\n";
        for (auto& lop : dsLop) {
            chienLuocXep->sapXep(dsPhong, *lop);
        }
    }
};

// Hàm nh?p s? nguyên an toàn, ch?ng trôi/l?p vô h?n
inline int nhapSoNguyenAnToan(const std::string& thongBao) {
    int val;
    while (true) {
        std::cout << thongBao;
        if (std::cin >> val) return val;
        std::cout << "[Loi] Vui long nhap mot so nguyen hop le!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
#endif
