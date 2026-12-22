#include "Nhap.h"
#include <cctype>
#include <iostream>
#include <sstream>

namespace Nhap {

std::string dong(const std::string& nhac) {
    std::cout << nhac << std::flush;
    std::string s;
    if (!std::getline(std::cin, s)) throw HetDuLieu();
    std::size_t dau = s.find_first_not_of(" \t\r");
    if (dau == std::string::npos) return "";
    std::size_t cuoi = s.find_last_not_of(" \t\r");
    return s.substr(dau, cuoi - dau + 1);
}

bool thuSoNguyen(const std::string& nhac, int min, int max, int& kq) {
    std::string s = dong(nhac);
    if (s.empty()) {
        std::cout << "  Loi: khong duoc de trong.\n";
        return false;
    }
    std::stringstream ss(s);
    int x;
    char du;
    if (!(ss >> x) || (ss >> du)) {
        std::cout << "  Loi: phai nhap mot so nguyen.\n";
        return false;
    }
    if (x < min || x > max) {
        std::cout << "  Loi: chi nhan gia tri tu " << min << " den " << max
                  << ".\n";
        return false;
    }
    kq = x;
    return true;
}

int soNguyen(const std::string& nhac, int min, int max) {
    int x = min;
    while (!thuSoNguyen(nhac, min, max, x)) {}
    return x;
}

std::string chuoi(const std::string& nhac) {
    while (true) {
        std::string s = dong(nhac);
        if (s.empty()) std::cout << "  Loi: khong duoc de trong.\n";
        else if (s.find('|') != std::string::npos)
            std::cout << "  Loi: khong dung ky tu '|'.\n";
        else return s;
    }
}

std::string ma(const std::string& nhac) {
    std::string s = chuoi(nhac);
    for (char& c : s)
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

}  // namespace Nhap
