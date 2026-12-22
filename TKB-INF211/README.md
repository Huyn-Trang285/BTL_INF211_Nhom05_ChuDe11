# INF211 - Chủ đề 11: Thời khóa biểu và lớp học phần

Chương trình console C++: quản lý phòng, giảng viên, lớp học phần; xếp lịch
(2 chiến lược); phát hiện xung đột; xem thời khóa biểu.

## Biên dịch và chạy (chạy tại thư mục gốc của dự án)

    g++ -std=c++17 -Wall -Wextra -o tkb src/*.cpp
    ./tkb                              (Windows: tkb.exe)
    ./tkb data/du_lieu_xung_dot.txt    (dữ liệu có sẵn lỗi)

Dev-C++: tạo Console Project, thêm mọi tệp trong `src/`, thêm `-std=c++17` ở
Project Options > Compiler Parameters. Bản Dev-C++ 5.11 (GCC 4.9.2) không nhận
cờ này: dùng `-std=c++14` (mã vẫn biên dịch được) hoặc bản Dev-C++ mới hơn.
Đặt thư mục `data` cạnh tệp .exe.

## Kiểm thử tự động (cần Python 3 và g++)

    python3 tests/run_tests.py

## Cấu trúc

    src/     mã nguồn (.h/.cpp)
    data/    dữ liệu mẫu (giả lập)
    tests/   33 ca kiểm thử hộp đen
