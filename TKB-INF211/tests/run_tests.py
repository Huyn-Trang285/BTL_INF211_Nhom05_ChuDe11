#!/usr/bin/env python3
"""Kiem thu hop den: bom du lieu vao stdin, so khop thong bao o stdout.
Chay tu thu muc goc:  python3 tests/run_tests.py   (can co g++)."""
import glob, json, os, shutil, subprocess, sys, tempfile

GOC = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TMP = tempfile.mkdtemp()
EXE = os.path.join(TMP, "tkb.exe")
subprocess.check_call(["g++", "-std=c++17", "-o", EXE]
                      + glob.glob(os.path.join(GOC, "src", "*.cpp")))
M, X = "du_lieu.txt", "du_lieu_xung_dot.txt"

# (chuc nang, du lieu vao, mong doi, tep, cac dong nhap, phai co, khong duoc co)
CA = [
 ("Chon menu", 'Nhap "abc"', "Bao nhap sai, hien lai menu", M, "abc 0", ["phai nhap mot so nguyen"], []),
 ("Chon menu", "Nhap dong rong", "Bao de trong, khong treo", M, ["", "0"], ["khong duoc de trong"], []),
 ("Chon menu", "Nhap 99 (ngoai pham vi)", "Bao pham vi 0-13", M, "99 0", ["chi nhan gia tri tu 0 den 13"], []),
 ("Thoat", "Nhap 0", "Ket thuc chuong trinh", M, "0", ["Tam biet"], []),
 ("Nhap lieu", "Het du lieu nhap (EOF)", "Thoat, khong lap vo han", M, "", ["Het du lieu nhap"], []),
 ("Them phong", "Phong ly thuyet A103, 60 cho", "Them thanh cong", M, "1 1 A103 60 0", ["Da them phong A103"], []),
 ("Them phong", "Ma trung A101", "Bao ma da ton tai", M, "1 1 A101 60 0", ["Ma phong da ton tai"], ["Da them"]),
 ("Them phong", 'So cho "0", "abc", roi 30', "Bao loi, cho nhap lai", M, "1 1 B1 0 abc 30 0", ["Da them phong B1", "phai nhap mot so nguyen", "tu 1 den 500"], []),
 ("sucChua()", "Phong chuyen dung 30 cho, 30 may, 25 ban quyen", "Suc chua = 25", M, "1 3 CD302 30 30 DOHOA 25 4 0", ["DOHOA | suc chua 25"], []),
 ("Them giang vien", "GV04, buoi sang", "Them thanh cong", M, ["2", "GV04", "Pham Thu Ha", "1", "0"], ["Da them giang vien GV04"], []),
 ("Them lop", "Lop thuc hanh may L09, 30 SV", "Them thanh cong", M, ["3", "2", "L09", "TH Mang", "30", "3", "1", "1", "0"], ["Da them lop L09"], []),
 ("Xep thu cong", "L02 vao A102, thu 3 tiet 1", "Xep thanh cong", M, "5 2 2 3 1 0", ["Xep thanh cong"], []),
 ("Trung phong", "L02 vao A101, thu 2 tiet 2", "Bao trung phong, khong luu", M, "5 2 1 2 2 0 9 1 0", ["TRUNG PHONG: A101, Thu 2 tiet 2"], ["| L02 |"]),
 ("Trung giang vien", "L03 (GV01) vao PM201, thu 2 tiet 1", "Bao trung giang vien", M, "5 3 3 2 1 0 0", ["TRUNG GIANG VIEN"], ["Xep thanh cong"]),
 ("Vuot suc chua", "L02 (45 SV) vao PM201 (40 may)", "Bao vuot suc chua", M, "5 2 3 3 1 0 0", ["VUOT SUC CHUA: lop L02"], ["Xep thanh cong"]),
 ("Sai loai phong", "Lop TH L03 vao A102", "Bao sai loai phong", M, "5 3 2 3 1 0 0", ["SAI LOAI PHONG: lop L03"], ["Xep thanh cong"]),
 ("Chuyen mon", "Lop AI L04 vao CD301 (AI)", "Xep thanh cong", M, "5 4 4 3 1 0", ["Xep thanh cong"], []),
 ("Chuyen mon", "Lop AI L04 vao phong may PM201", "Bao sai loai phong", M, "5 4 3 3 1 0 0", ["SAI LOAI PHONG: lop L04"], ["Xep thanh cong"]),
 ("Bien suc chua", "L05 (30 SV) vao TN401 (suc chua 30)", "Xep thanh cong", M, "5 5 5 3 1 0", ["Xep thanh cong"], []),
 ("Khung gio", "L02 (2 tiet) bat dau tiet 5", "Bao vuot qua buoi", M, "5 2 2 3 5 0 0", ["KHUNG GIO"], ["Xep thanh cong"]),
 ("Gioi han tiet", "L02 (2 tiet) bat dau tiet 10", "Bao vuot tiet 10", M, "5 2 2 3 10 0", ["vuot qua tiet 10"], ["Xep thanh cong"]),
 ("Hook ly thuyet", "Lop ly thuyet 4 tiet lien", "Bao toi da 3 tiet", M, ["3","1","L10","Giai tich","30","4","1","5","7","2","3","1","0","0"], ["khong qua 3 tiet"], ["Xep thanh cong"]),
 ("Hook thuc hanh", "Lop thuc hanh 1 tiet", "Bao toi thieu 2 tiet", M, ["3","2","L11","TH Mang","30","1","1","1","5","7","3","3","1","0","0"], ["phai tu 2 tiet"], ["Xep thanh cong"]),
 ("Xep thu cong", "Chon lop L01 da co lich", "Bao lop da duoc xep", M, "5 1 0", ["L01 da duoc xep"], []),
 ("Xep tu dong", "Tat ca lop, uu tien phong phu hop", "Xep het, khong xung dot", M, "6 2 8 0", ["L02 -> A102, Thu 2 tiet 1", "Khong co xung dot"], ["khong tim duoc"]),
 ("Doi chien luoc", "Chon uu tien giang vien, xep L02 (GV buoi chieu)", "Xep vao buoi chieu", M, "11 2 6 1 2 0", ["L02 -> A102, Thu 2 tiet 6"], []),
 ("Huy xep lop", "Huy L01 roi xem TKB phong A101", "Phong khong con lich", M, "7 1 9 1 0", ["Da huy xep lop L01", "Chua co lich"], []),
 ("TKB giang vien", "Chon GV01", "Liet ke lop L01 tiet 1-3", M, "10 1 0", ["Thu 2 | tiet 1-3 | L01"], []),
 ("Luu nhap", "Chap nhan luu L02 bi trung phong", "Kiem tra thay loi", M, "5 2 1 2 2 1 8 0", ["Da luu nhap", "Phat hien 1 loi"], []),
 ("Kiem tra xung dot", "Tep co 4 lich loi", "Liet ke du 4 loi", X, "8 0", ["Phat hien 4 loi", "TRUNG PHONG", "TRUNG GIANG VIEN", "VUOT SUC CHUA", "SAI LOAI PHONG"], []),
 ("Luu/Nap", "Them A103, luu, nap lai, xem danh sach", "Van con A103", M, "1 1 A103 60 12 13 4 0", ["Da luu vao", "Da nap du lieu", "A103 | Phong ly thuyet"], []),
 ("Doc tep", "Tep du lieu khong ton tai", "Chay voi du lieu rong", None, "5 0", ["Bat dau voi du lieu rong", "Chua co lop"], []),
 ("Doc tep", "Tep co dong sai dinh dang", "Bao so dong loi", "HONG", "0", ["dong 1: Dong khong dung dinh dang"], []),
]

kq = []
for i, (cn, vao, md, tep, nhap, co, khong) in enumerate(CA, 1):
    f = os.path.join(TMP, "d%d.txt" % i)
    if tep == "HONG":
        open(f, "w").write("XYZ|1\n")
    elif tep:
        shutil.copy(os.path.join(GOC, "data", tep), f)
    ds = nhap.split() if isinstance(nhap, str) else nhap
    out = subprocess.run([EXE, f], input="".join(x + "\n" for x in ds),
                         capture_output=True, text=True, timeout=10).stdout
    dat = all(c in out for c in co) and not any(k in out for k in khong)
    thuc = next((l for l in out.splitlines() if co[0] in l), "(khong thay)")
    for thua in ["Chon: ", "  Loi: ", " - "]:
        thuc = thuc.split(thua)[-1]
    thuc = thuc.replace(TMP + os.sep, "").strip()
    kq.append(dict(ma="KT%02d" % i, cn=cn, vao=vao, md=md, thuc=thuc, dat=dat))
    print(kq[-1]["ma"], "DAT " if dat else "LOI ", thuc[:90])

print("%d/%d ca dat" % (sum(r["dat"] for r in kq), len(kq)))
if "--json" in sys.argv:
    json.dump(kq, open(sys.argv[sys.argv.index("--json") + 1], "w"))
shutil.rmtree(TMP)
sys.exit(0 if all(r["dat"] for r in kq) else 1)
