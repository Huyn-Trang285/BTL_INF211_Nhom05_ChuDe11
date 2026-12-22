#include <iostream>
#include "Menu.h"
#include "Nhap.h"
#include "QuanLyLich.h"

int main(int argc, char* argv[]) {
    const std::string tep = argc > 1 ? argv[1] : "data/du_lieu.txt";
    QuanLyLich ql;
    try {
        ql.nap(tep);
        std::cout << "Da nap du lieu tu " << tep << "\n";
    } catch (const std::exception& e) {
        std::cout << "Bat dau voi du lieu rong (" << e.what() << ")\n";
    }
    Menu menu(ql, tep);
    try {
        menu.chay();
    } catch (const Nhap::HetDuLieu&) {
        std::cout << "\nHet du lieu nhap.\n";
    }
    std::cout << "Tam biet!\n";
    return 0;
}
