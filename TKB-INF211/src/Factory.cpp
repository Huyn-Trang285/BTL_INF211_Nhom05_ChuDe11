#include "Factory.h"
#include <sstream>
#include <stdexcept>

namespace Factory {

int sangSo(const std::string& s, int min, int max) {
    std::stringstream ss(s);
    int x;
    char du;
    if (!(ss >> x) || (ss >> du) || x < min || x > max)
        throw std::runtime_error("Gia tri so khong hop le: " + s);
    return x;
}

static void canDu(const std::vector<std::string>& o, std::size_t n) {
    if (o.size() < n) throw std::runtime_error("Thieu truong du lieu");
}

static int so(const std::string& s) { return sangSo(s, 1, 100000); }

std::unique_ptr<PhongHoc> taoPhong(const std::vector<std::string>& o) {
    canDu(o, 3);
    const std::string& loai = o[0];
    std::unique_ptr<PhongHoc> p;
    if (loai == "LT") {
        p.reset(new PhongLyThuyet(o[1], so(o[2])));
    } else if (loai == "PM") {
        canDu(o, 4);
        p.reset(new PhongMay(o[1], so(o[2]), so(o[3])));
    } else if (loai == "CD") {
        canDu(o, 6);
        p.reset(new PhongMayChuyenDung(o[1], so(o[2]), so(o[3]), o[4],
                                       so(o[5])));
    } else if (loai == "TN") {
        canDu(o, 5);
        p.reset(new PhongThiNghiem(o[1], so(o[2]), so(o[3]), so(o[4])));
    } else {
        throw std::runtime_error("Loai phong khong biet: " + loai);
    }
    return p;
}

std::unique_ptr<LopHocPhan> taoLop(const std::vector<std::string>& o,
                                   const GiangVien& gv) {
    canDu(o, 6);
    std::unique_ptr<LopHocPhan> lop;
    if (o[0] == "LT") {
        lop.reset(new LopLyThuyet(o[1], o[2], so(o[3]), so(o[4]), gv));
    } else if (o[0] == "TH") {
        canDu(o, 7);
        ThietBi tb = static_cast<ThietBi>(sangSo(o[6], 1, 3));
        std::string cm = o.size() > 7 ? o[7] : "";
        lop.reset(new LopThucHanh(o[1], o[2], so(o[3]), so(o[4]), gv, tb, cm));
    } else {
        throw std::runtime_error("Loai lop khong biet: " + o[0]);
    }
    return lop;
}

}  // namespace Factory
