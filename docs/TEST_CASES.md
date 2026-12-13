# Kiểm thử

PowerShell ở thư mục gốc, dùng cổng riêng theo engine. Chạy từng bộ một. Không cần tài khoản thật.

```powershell
npm.cmd install --prefix .deps --ignore-scripts --no-audit --save-exact playwright-core@1.66.0
$env:PQ_DB='mysql'
$env:PQ_WEB='1'
$env:PQ_TEST='1'
$env:PQ_GUI='1'
node backend/local.js
Remove-Item Env:PQ_WEB
Remove-Item Env:PQ_DB
Remove-Item Env:PQ_GUI
Remove-Item Env:PQ_TEST
```

Bỏ cả hai biến PQ_GUI và PQ_WEB cùng các lệnh dọn tương ứng nếu chỉ thử API. Chrome cần có sẵn hoặc đặt PQ_CHROME tới chrome.exe. Dùng PQ_DB=mysql để thử Oracle trên port 33494, mặc định MariaDB dùng 33492. Mỗi lần chạy tạo dữ liệu trong thư mục tạm mới. Chế độ GUI khởi động build/PixelQuest.exe --smoke và ghi preview.png, forest.png ở thư mục gốc. Script chạy riêng HTTP trên cổng động.

| Kiểm tra tự động | Kết quả cần đạt |
|---|---|
| Khởi tạo hai lần | Không lỗi, không nhân bản danh mục |
| Đăng ký trùng, sai mật khẩu, refresh lại bằng token cũ | 409, 401, 401 |
| Tải nhân vật tài khoản khác | 404 |
| Đi xuyên nhà, mua âm, thiếu tiền | 400 |
| Diệt 5 Slime, đánh lại ngay | Lên cấp 2, không cấp lại thưởng |
| Nhặt lặp, tách và gộp, sắp xếp | Chỉ nhặt một lần, bảo toàn số lượng |
| Nhận thưởng lặp, gửi giá 0, lưu version cũ | Không tăng vàng lặp, trừ đúng giá, 409 |
| Đăng xuất rồi đăng nhập | Giữ trang bị |
| Hai yêu cầu mua đồng thời cùng khóa | Cùng số dư, chỉ một giao dịch |
| Client C++ | Đăng nhập, tải nhân vật, hiển thị túi, nhiệm vụ, qua cổng, vẽ rừng |
| Admin | Player bị chặn, thay giá, thưởng, khóa, có nhật ký, phiên bị khóa trả 401 |

Cần thử thủ công thêm với bàn phím, chuột, màn hình DPI khác, rút mạng khi đang mua, túi đầy, trình duyệt admin và phiên chơi dài. Kiểm thử GUI dùng hành động theo kịch bản và đặt vị trí trước cổng, chưa đo đường di chuyển bằng phím.

## Kết quả bản mở rộng

| Kịch bản đã chạy | Kết quả |
|---|---|
| Oracle MySQL 8.4.5, migrate và seed nhiều lần, đóng pool trước SHUTDOWN | PASS |
| pq_report chạy database/workbench.sql, bị từ chối đọc users | PASS qua mysql2. Chưa mở ứng dụng Workbench |
| HTTP đăng ký, phiên, ownership, giao dịch đồng thời, lưu cũ và khóa người chơi | PASS |
| Mục tiêu ngoài tầm, sau vật cản và ở vùng khác | PASS, cả ba bị từ chối |
| Tạo bốn lớp trên hai tài khoản, giới hạn ba nhân vật, học kỹ năng có điều kiện, đi và về qua sáu vùng | PASS |
| Trang bị cả tám ô, tháo, bán, hạ Dragon và ghi victory | PASS với nhân vật Warrior được cấp tiền thử |
| Desktop đăng nhập, tải, qua cổng thật, khởi tạo và đóng thiết bị âm thanh | PASS |
| Chrome headless đăng nhập quản trị, hiển thị bảng và chọn danh mục vùng | PASS |
| WebAssembly nhập tài khoản bằng bàn phím, di chuyển, mở T, tạm dừng, lưu, tải lại | PASS. X tăng 1360 → 1496 và giữ 1496 ở lần đọc lại |
| WebAssembly nhấn E chuyển vùng, J đánh quái | PASS. Server trả zone 1 và damage 31 trong lần đo |
| Admin thay giá, thưởng, thêm item và quest, chỉnh quái, đóng vùng, ngừng bán, kiểm tra audit | PASS |
| Windows Intel UHD, 1280 × 720, khoảng 3 giây sau tải | Khoảng 60 FPS. Đo ngắn, không suy rộng cho toàn bộ game |

Các lượt chạy có thể cho giá trị sát thương khác khi chí mạng. Chrome có thể yêu cầu bấm vào canvas trước khi cho phát âm thanh. Kiểm thử không xác nhận chất lượng âm thanh bằng tai. Các cảnh báo Web Audio ScriptProcessorNode đến từ miniaudio đi kèm Raylib. Chưa kiểm chứng phiên dài, đóng trình duyệt đột ngột, tải lớn, thao tác phím xuyên suốt 6 vùng hoặc tất cả hộp thoại quản trị.
