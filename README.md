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

1. **Đăng ký** → tên 3–20 ký tự Latin không dấu, số hoặc dấu gạch dưới, email và mật khẩu ASCII 8–64 ký tự. Tab đổi ô. Không tái sử dụng mật khẩu thật cho bản demo.
2. **Đăng nhập → Tạo nhân vật**. Đặt tên, bấm chọn Cung thủ, Chiến binh, Pháp sư hoặc Sát thủ. Tối đa ba nhân vật mỗi tài khoản. Bấm vào nhân vật để chơi.
3. Gặp Trưởng làng đội mũ đỏ giữa làng. E → Nhiệm vụ → Nhận. Đi sang phải tới cổng xanh, nhấn E. Giữ J khi gần quái, nhấn F cạnh hổ phách sau khi giết quái. Hạ 5 Slime, trở về cổng bên trái, gặp Trưởng làng và Nhận thưởng.
4. **Cửa hàng** mua đồ. Vào I, chọn món rồi Dùng / Trang bị. Chọn **Chuyển** để di chuyển hoặc gộp ô. Giữ Shift khi chọn đích trống để tách một món. Sắp xếp xếp túi. T gặp cây kỹ năng. Đi qua các cổng phía đông đến Đền Rồng.
5. **Esc → Lưu và thoát** trước khi đóng. Trên web, thoát về đăng nhập rồi Ctrl+C tại cửa sổ máy chủ. Khi mất kết nối chọn Kết nối lại. Các bước di chuyển chưa được máy chủ xác nhận có thể mất.

| Điều khiển | Tác dụng |
|---|---|
| WASD, Shift, Space | Đi, chạy, lướt |
| J / 1, K / 2 | Đánh thường, dùng kỹ năng |
| 3, 4 | Hồi HP, MP |
| E, F | NPC hoặc cổng, nhặt đồ |
| I, B, Q, C, T, M | Túi, kho riêng, nhiệm vụ, nhân vật, kỹ năng, bản đồ |
| Esc, F11 | Menu và âm thanh, toàn màn hình desktop |

## Kho riêng và trang bị rơi từ quái

Mỗi nhân vật có 40 ô túi, 8 ô đang đeo và 40 ô kho MySQL riêng. Nhấn I, chọn một ô túi rồi chọn Gửi kho để gửi cả chồng. Nhấn B, chọn ô kho rồi chọn Lấy cả chồng để rút. Tách chồng trước khi gửi nếu chỉ muốn cất một phần. Đồ đang đeo cần Tháo trước. Kho dùng được ở mọi vùng.

Nhấn F để nhặt món gần nhất. Quái thường rơi 10% vũ khí, 10% giáp hoặc 80% hổ phách. Boss rơi 50% vũ khí hoặc 50% giáp. Mỗi lần hạ tạo một món nếu nhân vật còn dưới 40 vật rơi trên mặt đất ở tất cả các vùng. Thu nhặt bớt trước khi đánh boss.

| Cấp nhân vật tối thiểu | Bộ | Vũ khí (công) | Giáp (thủ) | Nguồn |
|---|---|---|---|---|
| 1 | Giáp gai | +11 | +4 | Quái rừng |
| 2 | Giáp ánh trăng | +16 | +6 | Boss rừng hoặc quái hang |
| 3 | Giáp pha lê | +21 | +8 | Boss hang hoặc quái ngục |
| 4 | Giáp hoàng hôn | +26 | +10 | Boss ngục hoặc quái lâu đài |
| 5 | Giáp tàn lửa | +31 | +12 | Boss lâu đài hoặc quái đền |
| 6 | Giáp rồng | +36 | +14 | Dragon |

V và G lần lượt là vũ khí và áo giáp. Số đi kèm là cấp. Chọn món để xem tên và chỉ số. Trang bị cũ vẫn dùng được từ cấp 1. Muốn thử lại các tỉ lệ, chạy bộ kiểm thử trên dữ liệu tạm theo hướng dẫn dưới đây.

Ở làng, đến gần Trưởng làng, nhấn E rồi chọn Cửa hàng để mua Áo choàng rêu (+4 phòng thủ theo cấu hình mặc định). Nhấn I, chọn áo trong túi và xem tổng phòng thủ trước và sau khi đổi. Chọn Dùng / Trang bị để mặc. Nhấn C để xem tên áo và phần phòng thủ áo đóng góp trong tổng Phòng thủ. Muốn tháo, nhấn I, chọn ô Áo giáp rồi nhấn Tháo.

## Cốt truyện sáu chương

Sáu vùng đều rộng 3.200 × 1.920. Nhân vật cũ có thể bắt đầu ở làng mà không cần tạo lại. Mira đứng bên phải Trưởng làng, tại (880, 480). Ở các vùng sau, người dẫn chuyện đứng phía trên cổng phía tây, tại (155, 340).

Nhấn M để xem bản đồ. Chấm xanh bạc hà đánh dấu người giao nhiệm vụ, hình thoi hồng đánh dấu đấu trường phía đông nam. Đứng gần NPC, nhấn E để nói chuyện, nhấn E lần nữa để nhận chương. Sau khi hạ boss, trở lại đúng NPC và nhấn E hai lần để nhận thưởng. Mục tiêu hiện dưới thanh máu. Phím Q vẫn dành cho nhiệm vụ phụ của Trưởng làng.

**Sân tập làng tân thủ.** Gặp Mira và nhấn E hai lần. Đi về phía cổng rừng rồi đi xuống phía nam tới hình thoi màu cam tại (1344, 816). Đứng gần bù nhìn, dùng J hoặc K đánh trúng một lần rồi trở về Mira để nhận thưởng. Bạn có thể tập lại bất kỳ lúc nào. Bù nhìn không đánh trả, không tiêu hao MP khi tập kỹ năng và không rơi đồ, cho vàng hay kinh nghiệm. Năm vùng sau vẫn có boss.

| Vùng | Người giao nhiệm vụ | Mục tiêu | Thưởng khi trả nhiệm vụ |
|---|---|---|---|
| Làng Tân Thủ | Mira | Đánh trúng bù nhìn | 75 XP, 40 vàng |
| Rừng Xanh | Rowan | Moonfang | 125 XP, 65 vàng |
| Hang Cổ | Flint | Stone Eye | 175 XP, 90 vàng |
| Ngục Lãng Quên | Nia | Gaoler | 225 XP, 115 vàng |
| Lâu Đài Bóng Tối | Alden | Ash Regent | 275 XP, 140 vàng |
| Đền Rồng | Sol | Dragon | 325 XP, 165 vàng |

Có thể qua cổng để khám phá tự do. Cốt truyện tính lần hạ boss sau khi nhận đúng chương. Nếu đã hạ trước, đợi boss hồi sinh sau 30 giây. Khi Dragon ngã xuống, chọn Continue rồi về gặp Sol để kết thúc truyện.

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

![Làng Tân Thủ](preview.png)
