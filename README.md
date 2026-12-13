# PixelQuest RPG · The Amber Trail

Action RPG chơi đơn, mã C++17/Raylib dùng chung trên Windows và WebAssembly. Express và mysql2 xử lý tài khoản, chiến đấu, giao dịch và lưu tiến trình. Game dùng tiếng Anh, trang quản trị dùng tiếng Việt.

## Chạy ngay trên máy này

Chọn **một** trong các tệp dưới đây. Chờ lần khởi động đầu tạo dữ liệu và giữ cửa sổ máy chủ mở.

| Tệp | Kết quả |
|---|---|
| [Play-MySQL.cmd](Play-MySQL.cmd) | Game Windows và MySQL Community Server 8.4.5 |
| [Play-Web.cmd](Play-Web.cmd) | MySQL và game trình duyệt tại [localhost](http://127.0.0.1:3781/play/). Bấm vào game để kích hoạt âm thanh |
| [Play.cmd](Play.cmd) | Phiên bản tương thích dùng MariaDB của XAMPP, giữ các tài khoản cũ |

Hai tệp MySQL dùng chung tài khoản và nhân vật. MariaDB có kho dữ liệu riêng. Không tự chuyển dữ liệu giữa hai hệ. Khi máy chủ đã chạy, có thể vào [trang quản trị](http://127.0.0.1:3781/) hoặc [game web](http://127.0.0.1:3781/play/) mà không chạy thêm tệp. Tránh dùng cùng nhân vật đồng thời ở hai cửa sổ.

1. **Create account** → tên 3–20 ký tự Latin không dấu, số hoặc dấu gạch dưới, email và mật khẩu ASCII 8–64 ký tự. Tab đổi ô. Không tái sử dụng mật khẩu thật cho bản demo.
2. **Sign in → New hero**. Đặt tên, bấm chọn Archer, Warrior, Mage hoặc Assassin. Tối đa ba nhân vật mỗi tài khoản. Bấm vào nhân vật để chơi.
3. Gặp Keeper đội mũ đỏ giữa làng. E → Quests → Accept. Đi sang phải tới cổng xanh, nhấn E. Giữ J khi gần quái, nhấn F cạnh hổ phách sau khi giết quái. Hạ 5 Slime, trở về cổng bên trái, gặp Keeper và Claim.
4. **Shop** mua đồ. Vào I, chọn món rồi Use / Equip. Move chuyển hoặc gộp ô. Giữ Shift khi chọn đích trống để tách một món. Sort xếp túi. T gặp cây kỹ năng. Đi qua các cổng phía đông đến Dragon Temple.
5. **Esc → Save and exit** trước khi đóng. Trên web, thoát về đăng nhập rồi Ctrl+C tại cửa sổ máy chủ. Khi mất kết nối chọn Reconnect. Các bước di chuyển chưa được máy chủ xác nhận có thể mất.

| Điều khiển | Tác dụng |
|---|---|
| WASD, Shift, Space | Đi, chạy, lướt |
| J / 1, K / 2 | Đánh thường, dùng kỹ năng |
| 3, 4 | Hồi HP, MP |
| E, F | NPC hoặc cổng, nhặt đồ |
| I, Q, C, T, M | Túi, nhiệm vụ, nhân vật, kỹ năng, bản đồ |
| Esc, F11 | Menu và âm thanh, toàn màn hình desktop |

## Quản trị và Workbench

Đăng ký tài khoản quản trị như một người chơi. Thoát máy chủ rồi chạy trong PowerShell từ thư mục dự án, thay TEN_TAI_KHOAN bằng tên đã đăng ký.

```powershell
$env:PQ_DB='mysql'
node backend/local.js admin TEN_TAI_KHOAN
```

Mở lại game rồi vào trang quản trị. Để chỉ chạy dịch vụ, dùng `node backend/local.js` sau khi đặt PQ_DB như trên. Không có mật khẩu admin mặc định. Dashboard cho xem nhân vật, lớp, cấp, ngày đăng ký, lịch sử, khóa người dùng, tạo/sửa vật phẩm và nhiệm vụ, chỉnh quái, mở/đóng vùng và bật/tắt món hàng.

**MySQL Workbench** là giao diện tùy chọn. Máy chủ trong dự án khởi động riêng, không cài Windows Service. Khi bản MySQL đang chạy, tạo kết nối Standard TCP/IP với host 127.0.0.1, port 33493, username pq_report, schema pixelquest_db. Mật khẩu riêng được tạo lần đầu trong `%LOCALAPPDATA%\PixelQuestMySQL84.workbench.json`. Mở tệp này cục bộ để lấy trường password, không chia sẻ hoặc commit. Chạy [workbench.sql](database/workbench.sql) để xem dữ liệu. Tài khoản báo cáo không đọc bảng tài khoản, phiên và receipt.

Dữ liệu MySQL ở `%LOCALAPPDATA%\PixelQuestMySQL84`. Tệp .json cùng tên chứa bí mật dịch vụ. MariaDB dùng PixelQuestDB và cổng 33491. Không xóa hoặc sao chép các tệp bí mật vào thư mục dự án. Nếu máy báo trùng cổng, kiểm tra cửa sổ dịch vụ đang dùng 3781 trước khi chạy thêm bản khác.

## Dựng lại từ mã nguồn

Windows x64, MSYS2 MinGW64 có g++, libcurl và header, objdump, Ninja, CMake, Node.js và npm, PowerShell, curl.exe, tar. Web cần Python 3. Đã chạy với GCC 16.2, CMake 4.4, Node 26.8, Raylib 5.5, nlohmann/json 3.11.3 và Emscripten 4.0.20. Các thư viện Node được khóa bằng package-lock.json. Tệp tải lớn chỉ đặt trong .deps. Lần build đầu cần mạng.

```powershell
./build.ps1
./prepare-optional.ps1 -MySQL -Web
./build-web.ps1
```

Sau khi sửa C++ hoặc world.json, chạy `cmake --build build` rồi `./build-web.ps1`. Nếu đổi phiên bản Raylib cần biên dịch lại các tệp đối tượng web. Không mở HTML bằng file://. Nếu dùng MySQL riêng, tạo schema trống, cấu hình backend/.env theo mẫu, JWT_ACCESS_SECRET ít nhất 32 ký tự và DB_PUBLIC_KEY trỏ đến public_key.pem của server khi dùng xác thực RSA. Cấp quyền SELECT, INSERT, UPDATE, DELETE, CREATE, REFERENCES trên schema cho ứng dụng. Chạy `node --env-file=backend/.env backend/server.js` và mở build/PixelQuest.exe. PQ_API trên desktop có thể đặt thành URL có hậu tố /api/v1/. Bản đi kèm chỉ phục vụ loopback.

## Hồ sơ

- [Báo cáo và mục lục đồ án](docs/BAO_CAO.md)
- [Cách chạy kiểm thử](docs/TEST_CASES.md)
- [Nhật ký và hạn chế](docs/PROGRESS.md)
- [Kế hoạch gốc](PLAN.md)

![Starter Village](preview.png)
