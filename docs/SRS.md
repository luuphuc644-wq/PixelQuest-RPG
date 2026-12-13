# Đặc tả yêu cầu phần mềm

## Phạm vi và người dùng

Bản Windows và WebAssembly dùng chung máy chủ cục bộ, mỗi nhân vật được điều khiển bởi một người tại một thời điểm. Người chơi dùng bàn phím, chuột và tài khoản game. Quản trị viên quản lý danh mục qua trình duyệt. Người chấm đồ án có thể dùng kết nối pq_report để đối chiếu SQL. Không xử lý tiền thật hay chơi đồng thời theo nhóm.

| Mã | Hành vi quan sát được | Điều kiện nghiệm thu | Nơi kiểm chứng |
|---|---|---|---|
| FR01 | Tạo tài khoản và phiên | Chặn trùng, băm mật khẩu, refresh cũ bị từ chối | server.js, test.js |
| FR02 | Chọn nghề và nhân vật | Tối đa ba, chỉ chủ sở hữu đọc/xóa, xóa cần tên | server.js |
| FR03 | Điều hướng | Di chuyển theo thời gian, cản vật, đổi vùng tại cổng | main.cpp, game.js |
| FR04 | Tấn công | Máy chủ kiểm tra vùng, đường ngắm, tầm, hồi chiêu, MP, trạng thái sống | combat.js, game.js |
| FR05 | Tăng trưởng | Giữ EXP thừa, chống tiêu điểm hai lần và bỏ qua nút cha | game.js |
| FR06 | Vật phẩm | Bảo toàn số lượng khi di chuyển, gộp, tách và thay trang bị | bag, test.js |
| FR07 | Nhiệm vụ | Khớp loại quái, đủ số lượng và chỉ trả thưởng một lần | progress |
| FR08 | Kinh tế | Giá và phần thưởng do máy chủ xác định, rollback khi lỗi | game.js, history |
| FR09 | Lưu | Kiểm tra version, phục hồi vị trí sau đăng nhập | web-test.js |
| FR10 | Quản trị | Kiểm tra quyền, khóa tài khoản, sửa nội dung có nhật ký | admin.js |
| FR11 | Web | JS Fetch cùng nguồn, không chặn vòng lặp, dữ liệu giống desktop | web.hpp, web-test.js |
| FR12 | Phản hồi | Thanh chỉ số, hình động, âm thanh, thông tin lỗi, màn thắng/thua | media.hpp, main.cpp |

## Phi chức năng

1. Mục tiêu 60 FPS ở khung 1280 × 720. Lấy mẫu sau tải. Cần đo thêm trong điều kiện máy yếu và nhiều hiệu ứng.
2. Mỗi giao dịch ghi trong một transaction. Quyền người chơi lấy từ JWT và phiên còn hiệu lực. Dùng tham số cho giá trị SQL, danh sách cố định cho tên cột. Giới hạn JSON 8 KiB. Không ghi mật khẩu hoặc token vào log.
3. HTTP chỉ nghe loopback trong cấu hình đi kèm. Client giữ token trong bộ nhớ. Thời gian chờ 4,5 giây desktop và 6 giây web. Khôi phục kết nối nạp trạng thái từ server. Không hứa phục hồi chuyển động chưa lưu.
4. Dữ liệu cũ được giữ. Thêm bảng bằng CREATE TABLE IF NOT EXISTS, seed bằng INSERT IGNORE. Không đổi thứ tự định danh quái, vùng, kỹ năng đã phát hành.
5. Kiểm thử tự động phải dùng DB tạm. Tách tài khoản báo cáo và tài khoản ứng dụng. Mở Internet, nhiều người chơi thời gian thực, chống gian lận toàn diện và sao lưu tự động nằm ngoài phạm vi bản cục bộ.
