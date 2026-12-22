#ifndef NHAP_H
#define NHAP_H
#include <string>

// Nhap lieu an toan: luon doc ca dong bang getline roi moi chuyen doi.
namespace Nhap {
    struct HetDuLieu {};   // nem khi gap EOF de khong lap vo han
    std::string dong(const std::string& nhac);
    bool thuSoNguyen(const std::string& nhac, int min, int max, int& kq);
    int soNguyen(const std::string& nhac, int min, int max);
    std::string chuoi(const std::string& nhac);
    std::string ma(const std::string& nhac);   // chuoi viet hoa
}

#endif
