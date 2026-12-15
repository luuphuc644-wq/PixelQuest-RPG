# PixelQuest RPG · The Amber Trail

Action RPG chơi đơn, mã C++17/Raylib dùng chung trên Windows và WebAssembly. Express và mysql2 xử lý tài khoản, chiến đấu, giao dịch và lưu tiến trình. Game và trang quản trị dùng tiếng Việt, giữ nguyên tên quái.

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
3. Gặp Trưởng làng đội mũ đỏ giữa làng. E → Nhiệm vụ → Nhận. Đi sang phải đến cầu gỗ có biển Rừng Xanh, nhấn E. Giữ J khi gần quái, nhấn F cạnh hổ phách sau khi giết quái. Hạ 5 Slime, trở về cổng bên trái, gặp Trưởng làng và Nhận thưởng.
4. Gặp **An** bên trái Trưởng làng để mua đồ. Gặp **Bình** bên phải Mira để bán đồ trong túi với nửa giá gốc, làm tròn xuống. Đến gần quầy rồi nhấn E. Vào I, chọn món rồi nhấn nút dùng hoặc mặc đồ. Chọn **Chuyển** để di chuyển hoặc gộp ô. Giữ Shift khi chọn đích trống để tách một món. Chọn **Sắp xếp** để xếp lại túi. Phím T mở cây kỹ năng. Đi theo các lối nối trên bản đồ để tới Đền Rồng.
5. **Esc → Lưu và thoát** trước khi đóng. Trên web, thoát về đăng nhập rồi Ctrl+C tại cửa sổ máy chủ. Khi mất kết nối chọn Kết nối lại. Các bước di chuyển chưa được máy chủ xác nhận có thể mất.

| Điều khiển | Tác dụng |
|---|---|
| WASD, Shift, Space | Đi, chạy, lướt |
| J / 1, K / 2 | Đánh thường, dùng kỹ năng |
| 3, 4 | Hồi HP, MP |
| E, F | Nói chuyện hoặc qua lối nối, nhặt đồ |
| V | Chọn thẻ kỹ năng hoặc xem các thẻ đã gắn |
| L, R | Gắn lõi, trở về đầu vùng khi bị kẹt |
| I, B, Q, C, T, M | Túi, kho riêng, nhiệm vụ, nhân vật, kỹ năng, bản đồ |
| Esc, F11 | Menu và âm thanh, toàn màn hình desktop |

## Đường đến trùm

**Làng Tân Thủ** vừa một màn hình 1.280 × 720. Cổng vào rừng ở rìa phải. Năm vùng chiến đấu có diện tích 4.800 × 1.920 mỗi vùng, chia thành sáu khu theo hai hàng và ba cột. Lối đi nằm ở mép khu. Nhấn M để xem sơ đồ, vị trí, cấp gợi ý và các cửa đã mở. Hạ hai quái ở hai điểm sinh khác nhau trong khu rồi đến cửa và nhấn E. Đánh lại cùng một quái chỉ tính một lần cho việc mở cửa.

Từ ô trên bên trái, bạn có thể đi phải rồi đi phải tiếp, hoặc rẽ xuống để vào ô giữa hàng dưới. Bạn cũng có thể xuống ngay từ đầu rồi rẽ phải. Cả ba đường đều dẫn tới phòng trùm ở góc dưới bên phải. Cấp gợi ý là thông tin để cân nhắc, bạn có thể đi sớm nếu đã mở đường.

Sau khi hạ trùm, nhấn F nhặt đồ trước khi nhấn R về đầu vùng. Trả nhiệm vụ cho người hướng dẫn. Lúc này đường tắt ở góc đông bắc khu đầu đã mở và dẫn về phòng trùm. Cửa sang vùng kế tiếp nằm ở mép đông phòng trùm. Tiến độ được lưu riêng cho từng nhân vật.

| Vùng | Cấp khi vào / khi gặp trùm | Đòn riêng | Bẫy |
|---|---|---|---|
| Rừng Xanh | 1 / 4 | Nanh trăng | Không có |
| Hang Cổ | 3 / 6 | Mưa tinh thể | Gai tinh thể |
| Ngục Lãng Quên | 5 / 8 | Xiềng ngục | Chông |
| Lâu Đài Bóng Tối | 7 / 10 | Ấn bóng tối | Ấn lửa tím |
| Đền Rồng | 9 / 12 | Hơi thở rồng | Dung nham |

Bẫy đổi từ màu xám sang vàng trước khi kích hoạt. Ra khỏi phạm vi vòng tròn hoặc lướt đúng lúc. Trùm báo trước đòn đánh bằng vùng đỏ, xen kẽ sóng chấn động và chuyển sang cuồng nộ khi còn một nửa máu. Sau khi trùm tung đòn, nếu bạn còn trong tầm và không bị tường chắn, một trong bốn phím **Z, X, H, N** sẽ hiện ra trong 1,55 giây. Bấm đúng gây sát thương bằng 16% máu tối đa của trùm hoặc kết liễu nếu trùm còn 20% máu trở xuống. Bấm sai mất lượt đó.

### Lớp nhân vật và vũ khí

| Lớp | Máu cấp 1 | Nội tại |
|---|---:|---|
| Cung thủ | 100 | Tăng 12% sát thương khi cách mục tiêu ít nhất 220 đơn vị |
| Chiến binh | 124 | Tăng 10% sát thương khi cách mục tiêu tối đa 90 đơn vị |
| Pháp sư | 100 | Đánh thường trúng quái hồi 3 năng lượng |
| Sát thủ | 108 | Đòn đầu trong 1,7 giây sau lướt tăng 25% sát thương |

Mỗi cấp tăng 12 máu tối đa. Tổng thưởng sát thương từ nội tại và thẻ theo điều kiện tối đa 50% trước chí mạng. Phím C hiển thị thông tin lớp, vũ khí, tầm và nhịp đánh. Đổi vũ khí chỉ đổi đòn thường. Phím K luôn dùng kỹ năng theo lớp.

| Vũ khí | Tầm đánh | Khoảng nghỉ giữa đòn thường |
|---|---:|---:|
| Cung | 336 | 455 ms |
| Kiếm | 118 | 530 ms |
| Trượng | 362 | 560 ms |
| Song đao | 114 | 345 ms |

Nhấn I. Bên trái là 40 ô túi, bên phải là nhân vật và 8 ô trang bị. Lọc **Vũ khí** hoặc **Giáp**, chọn món và xem thay đổi công, thủ hoặc tốc độ. Chọn **Cầm vũ khí**, **Mặc giáp** hoặc **Trang bị**. Khi thay đồ, món cũ trở về túi. Chọn ô đang đeo bên phải và nhấn **Tháo trang bị** để cất món đó. Khi không cầm vũ khí, nhân vật dùng kiểu đánh mặc định của lớp.

Mỗi hai cấp nhân vật, mỗi lần đầu hạ một trùm và lần đầu dọn cả hai nhánh trong cùng một vùng đều cho một lõi, tối đa sáu lõi. Nhấn L để gắn vĩnh viễn. Mỗi loại nhận tối đa ba điểm, mỗi điểm cộng 2 công, 1 thủ hoặc 6 tốc độ.

**Thẻ kỹ năng (V).** Cấp 2 cho một lượt. Lần đầu hạ trùm ở mỗi vùng cũng cho một lượt, tối đa bốn lượt cho một nhân vật. Mỗi lượt đề xuất ba thẻ khác nhau trong tám thẻ. Dùng phím trái, phải hoặc chuột để chọn, nhấn Enter hoặc nút Gắn vĩnh viễn để xác nhận. Thẻ kích hoạt tự động và không tiêu hao lõi hay điểm kỹ năng. Lựa chọn chưa xác nhận được giữ nguyên khi đăng nhập lại. Rê chuột lên bốn ô dưới bảng để xem lại tác dụng của thẻ.

**Giao diện.** Nhấp các biểu tượng trên thanh dưới để mở túi, kho, bảng thẻ, lõi, bản đồ và các mục khác. Rê chuột để xem tên mục. Trong túi và kho, C chỉ cấp trang bị, x chỉ số lượng. Chọn món để xem chi tiết.

Kỹ năng K hồi trong 1,6 giây. Đòn thường vẫn dùng được trong lúc chờ. Lướt bằng Space tốn 25 thể lực, hồi trong 1,2 giây và miễn sát thương trong 0,2 giây. Các thanh dưới màn hình hiển thị thời gian còn lại.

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

Ở làng, gặp An ở (242, 362) để mua vật phẩm hoặc gặp Bình ở (865, 345) để bán. Trong túi, C là cấp trang bị và x là số lượng.

## Cốt truyện sáu chương

Mira đứng phía nam Trưởng làng tại (565, 554). Ở các vùng sau, người dẫn chuyện đứng phía trên cửa phía tây tại (155, 340). Bản lưu cũ có vị trí nằm ngoài vùng mới hoặc trùng công trình sẽ tự chuyển tới điểm vào an toàn.

Nhấn M để xem bản đồ. Chấm xanh bạc hà đánh dấu người giao nhiệm vụ, hình thoi hồng đánh dấu đấu trường phía đông nam. Đứng gần NPC, nhấn E để nói chuyện, nhấn E lần nữa để nhận chương. Sau khi hạ boss, trở lại đúng NPC và nhấn E hai lần để nhận thưởng. Mục tiêu hiện dưới thanh máu. Phím Q vẫn dành cho nhiệm vụ phụ của Trưởng làng.

**Sân tập làng tân thủ.** Gặp Mira và nhấn E hai lần. Đi sang phải đến sân tập tại (968, 554). Đứng gần bù nhìn, dùng J hoặc K đánh trúng một lần rồi trở về Mira để nhận thưởng. Bạn có thể tập lại bất kỳ lúc nào. Bù nhìn không đánh trả, không tiêu hao MP khi tập kỹ năng và không rơi đồ, cho vàng hay kinh nghiệm. Năm vùng sau vẫn có boss.

| Vùng | Người giao nhiệm vụ | Mục tiêu | Thưởng khi trả nhiệm vụ |
|---|---|---|---|
| Làng Tân Thủ | Mira | Đánh trúng bù nhìn | 75 XP, 40 vàng |
| Rừng Xanh | Rowan | Moonfang | 125 XP, 65 vàng |
| Hang Cổ | Flint | Stone Eye | 175 XP, 90 vàng |
| Ngục Lãng Quên | Nia | Gaoler | 225 XP, 115 vàng |
| Lâu Đài Bóng Tối | Alden | Ash Regent | 275 XP, 140 vàng |
| Đền Rồng | Sol | Dragon | 325 XP, 165 vàng |

Có thể qua cổng để khám phá tự do. Cốt truyện tính lần hạ boss sau khi nhận đúng chương. Nếu đã hạ trước, đợi boss hồi sinh sau 30 giây. Khi Dragon ngã xuống, chọn Tiếp tục rồi về gặp Sol để kết thúc truyện.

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

Sau khi sửa C++, world.json hoặc sunset.png, chạy `cmake --build build` rồi `./build-web.ps1`. Nếu đổi phiên bản Raylib cần biên dịch lại các tệp đối tượng web. Không mở HTML bằng file://. Nếu dùng MySQL riêng, tạo schema trống, cấu hình backend/.env theo mẫu, JWT_ACCESS_SECRET ít nhất 32 ký tự và DB_PUBLIC_KEY trỏ đến public_key.pem của server khi dùng xác thực RSA. Cấp quyền SELECT, INSERT, UPDATE, DELETE, CREATE, REFERENCES trên schema cho ứng dụng. Chạy `node --env-file=backend/.env backend/server.js` và mở build/PixelQuest.exe. PQ_API trên desktop có thể đặt thành URL có hậu tố /api/v1/. Bản đi kèm chỉ phục vụ loopback.

![Làng Tân Thủ](preview.png)

## Kiểm tra giao diện và thẻ kỹ năng

- Chạy `node backend/world-test.js` để kiểm tra các nhánh và cửa. Chạy `node backend/encounter-test.js` để thử bẫy, phản công và bốn kiểu đánh.
- Chạy `node backend/cards-test.js` để kiểm tra hiệu ứng thẻ, giới hạn bốn lượt và điều kiện kích hoạt trên dữ liệu giả lập.
- Sau khi biên dịch, chạy `build/PixelQuest.exe --gallery` từ thư mục dự án để xuất ảnh từ bộ dựng hình vào `.deps/art-*.png`. Chế độ này chạy ngoại tuyến. Ảnh bốn lớp ghép các thời điểm thi triển và trúng đòn để so sánh hiệu ứng.
- Bản Windows cần có `sunset.png` cạnh tệp chạy. CMake tự sao chép ảnh khi biên dịch. Bản web nhúng ảnh vào `pixel.wasm`. Sau khi cập nhật máy chủ và bản web, nhấn Ctrl+F5 để tải lại.
