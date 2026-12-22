#ifndef FACTORY_H
#define FACTORY_H
#include <memory>
#include <string>
#include <vector>
#include "PhongHoc.h"

// SIMPLE FACTORY: noi duy nhat biet ma loai ung voi lop C++ nao.
namespace Factory {
    int sangSo(const std::string& s, int min, int max);
    // {maLoai, ma, soCho, <truong rieng...>}
    std::unique_ptr<PhongHoc> taoPhong(const std::vector<std::string>& o);
    // {maLoai, ma, tenMon, siSo, soTiet, maGV, <thietBi, chuyenMon>}
    std::unique_ptr<LopHocPhan> taoLop(const std::vector<std::string>& o,
                                       const GiangVien& gv);
}

#endif
