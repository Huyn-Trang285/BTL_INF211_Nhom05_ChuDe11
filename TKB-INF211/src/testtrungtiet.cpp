#ifndef TIET_HOC_H
#define TIET_HOC_H
#include <string>

// Mot tiet hoc trong tuan: thu 2..7, tiet 1..10 (tiet 1-5 la buoi sang).
class TietHoc {
public:
    static const int THU_MIN = 2, THU_MAX = 7;
    static const int TIET_MIN = 1, TIET_MAX = 10, TIET_CUOI_SANG = 5;

    TietHoc(int thu = THU_MIN, int tiet = TIET_MIN);
    int thu() const { return thu_; }
    int tiet() const { return tiet_; }
    bool buoiSang() const { return tiet_ <= TIET_CUOI_SANG; }

    bool operator==(const TietHoc& khac) const;
    bool operator<(const TietHoc& khac) const;
    std::string moTa() const;

    // Khoang trung giua hai buoi hoc (tiet bat dau + so tiet, so tiet >= 1).
    // Tra ve chuoi rong neu khong trung.
    static std::string moTaTrung(const TietHoc& a, int soTietA,
                                 const TietHoc& b, int soTietB);

private:
    int thu_;
    int tiet_;
};

#endif
