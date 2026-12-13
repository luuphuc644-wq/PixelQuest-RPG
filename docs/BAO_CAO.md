# PixelQuest RPG · Hồ sơ đồ án

**Đề tài** phát triển game nhập vai hành động 2D đa nền tảng, quản lý tiến trình và nội dung bằng dịch vụ REST và MySQL.

## 1. Bài toán và mục tiêu

Một game nhập vai cần lưu chỉ số, vật phẩm và nhiệm vụ sau khi thoát. Khi cùng một thao tác mua hoặc nhận thưởng được gửi lại, hệ thống phải giữ dữ liệu nhất quán. PixelQuest dùng ứng dụng C++ cho hiển thị và điều khiển, dịch vụ HTTP kiểm tra quyền và áp dụng luật chơi, MySQL cho các thay đổi có liên quan trong một giao dịch. Hai đích biên dịch cho phép chơi cùng nhân vật trên Windows hoặc trình duyệt.

Mục tiêu kiểm chứng là hoàn thành được vòng chơi từ tài khoản mới đến nhận phần thưởng, học kỹ năng, đổi trang bị và hạ boss. Mục tiêu quản trị là thay đổi nội dung và đối chiếu kết quả với dữ liệu thực trong giới hạn tài khoản được cấp.

## 2. Phân tích và thiết kế

| Tài liệu | Nội dung chính |
|---|---|
| [SRS](SRS.md) | Phạm vi, tác nhân, yêu cầu chức năng và phi chức năng, truy vết |
| [GDD](GDD.md) | Cân bằng lớp, kinh tế, cây kỹ năng, bản đồ, hình ảnh và âm thanh |
| [BFD và Use Case](USE_CASE.md) | Phân rã chức năng, sơ đồ tổng quát và 11 ca chi tiết |
| [Kiến trúc](ARCHITECTURE.md) | Sequence, Component, Class, Deployment, Activity và trạng thái |
| [ERD và từ điển dữ liệu](DATABASE.md) | Bảng, quan hệ, ràng buộc, thay đổi cấu trúc và sao lưu |
| [REST API](API.md) và [OpenAPI](openapi.json) | Định tuyến, tham số và lỗi |
| [Kiểm thử](TEST_CASES.md) và [nhật ký](PROGRESS.md) | Kịch bản, kết quả, cách tái hiện và giới hạn |
| [Hướng dẫn vận hành](../README.md) | Windows, trình duyệt, Workbench, quản trị, build và cấu hình |

## 3. Cài đặt

Game cập nhật theo delta time, ánh xạ tọa độ chuột về khung nhìn ảo, dùng texture nền tĩnh và atlas nhân vật. Phiên bản desktop gom request trên luồng bất đồng bộ, còn WASM gửi yêu cầu qua JavaScript và nhận kết quả ở khung hình sau. Cả hai không giữ thông tin kết nối SQL.

Mỗi thao tác nhân vật khóa người dùng và nhân vật tương ứng. Ví dụ mua vật phẩm kiểm tra phạm vi NPC, giá từ danh mục, số dư và dung lượng túi. Nếu đủ điều kiện, dịch vụ ghi túi, lịch sử, vàng, phiên bản và biên nhận trong cùng giao dịch. Yêu cầu có cùng khóa và nội dung nhận kết quả đã lưu. Lỗi giữa các bước kích hoạt rollback.

## 4. Kịch bản bảo vệ

1. Khởi chạy Play-MySQL.cmd, đăng ký và tạo Archer. Chạy truy vấn nhân vật trong Workbench để đối chiếu.
2. Nhận nhiệm vụ đầu, ra rừng. Trình bày điểm sinh quái, thanh máu, đòn thường, kỹ năng, vật rơi và nhận thưởng.
3. Mở cây kỹ năng, thử mở Fury trước Focus, sau đó mở đúng thứ tự. Mua và đeo món đồ. So sánh chỉ số trước và sau.
4. Thoát có lưu. Dùng Play-Web.cmd đăng nhập cùng tài khoản và kiểm tra tiến trình.
5. Mở quản trị bằng tài khoản khác. Đổi giá một vật phẩm, nạp lại nhân vật, đối chiếu giá và history. Chạy bộ kiểm thử độc lập để minh họa chặn truy cập chéo, gửi lặp, thử đủ trang bị và hạ Dragon.

## 5. Đánh giá

Đã kiểm chứng MySQL Community Server 8.4.5 tách biệt khỏi MariaDB. Client Windows và web gọi API thật. Bài thử Chrome dùng phím D, T, Esc, E và J, kiểm tra vị trí sau tải lại và sát thương server. Các phép thử đến Dragon sử dụng dữ liệu được cấp riêng trong database thử, không chứng minh đã chơi thủ công từ đầu đến cuối. Xem kết quả định lượng ở TEST_CASES.

Bài toán còn mở gồm xác minh liên tục tốc độ di chuyển, mô phỏng sát thương nhận độc lập với yêu cầu client, đo tải dài hạn, phát hành HTTPS và khôi phục từ sao lưu. Cần bổ sung thông tin trường, tác giả và giảng viên theo mẫu của đơn vị đào tạo trước khi nộp.

## 6. Nguồn triển khai

Dữ liệu từ PLAN.md, mã nguồn, database/schema.sql, database/seed.sql, game-client/world.json và kết quả chạy tại dự án này. Hình nhân vật, giao diện và giai điệu được tạo bằng mã. Thư viện bên thứ ba gồm Raylib, nlohmann/json, libcurl, Emscripten và các phụ thuộc trong backend/package-lock.json. Giấy phép gốc nằm trong gói thư viện. Không đóng gói lại MySQL hoặc SDK làm tài sản game.
