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
3. Đọc lời mở đầu rồi gặp **Mira** ở phía nam làng. Nhấn E để nhận nhiệm vụ, tới sân tập bên phải và dùng J hoặc K đánh bù nhìn. Quay lại gặp Mira để trả nhiệm vụ. Trưởng làng giao nhiệm vụ phụ. Đến cửa Rừng Xanh ở mép phải làng rồi nhấn E để bắt đầu ải đầu tiên.
4. Gặp **An** bên trái Trưởng làng để mua đồ. Gặp **Bình** bên phải Mira để bán đồ trong túi với nửa giá gốc, làm tròn xuống. Đến gần quầy rồi nhấn E. Vào I, chọn món rồi nhấn nút dùng hoặc mặc đồ. Chọn **Chuyển** để di chuyển hoặc gộp ô. Giữ Shift khi chọn đích trống để tách một món. Chọn **Sắp xếp** để xếp lại túi. Phím T mở cây kỹ năng. Đi theo các lối nối trên bản đồ để tới Đền Rồng.
5. **Esc → Lưu và thoát** trước khi đóng. Trên web, thoát về đăng nhập rồi Ctrl+C tại cửa sổ máy chủ. Khi mất kết nối chọn Kết nối lại. Các bước di chuyển chưa được máy chủ xác nhận có thể mất.

| Điều khiển | Tác dụng |
|---|---|
| WASD, Shift, Space | Đi, chạy, lướt |
| J / 1 | Đánh thường, giữ phím để đánh liên tục |
| K / 2, U, O | Ba chiêu chủ động. Cũng có thể nhấn biểu tượng ở thanh dưới |
| P | Xem bộ chiêu, cấp mở khóa, lượng năng lượng cần dùng và thời gian hồi |
| G | Mở lò rèn để ghép ba vũ khí |
| Y | Gọi quái hoặc trùm trở lại ngay khi phòng đang đếm ngược |
| Enter | Hồi sinh tại làng khi gục ngã, giữ đồ và tiến trình |
| 3, 4 | Hồi HP, MP |
| E, F | E tương tác hoặc qua cửa. F nhặt món gần nhất, thu cả phòng khi đã dọn xong |
| V | Xem bộ thẻ. Khi lên cấp, bảng chọn tự hiện |
| L, R | Gắn lõi, trở về đầu vùng khi bị kẹt |
| I, B, Q, C, T, M | Túi, kho riêng, nhiệm vụ, nhân vật, kỹ năng, bản đồ |
| Esc, F11 | Menu và âm thanh, toàn màn hình desktop |

## Đường đến trùm

**Làng Tân Thủ** vừa một màn hình 1.280 × 720. Cổng vào rừng ở rìa phải. Năm vùng chiến đấu có diện tích 4.800 × 1.920 mỗi vùng, chia thành sáu khu theo hai hàng và ba cột. Lối đi nằm ở mép khu. Nhấn M để xem sơ đồ, vị trí, cấp gợi ý và các cửa đã mở. Hạ hết các đợt quái để mở lối tiếp theo. Đầu Rừng Xanh có ba đợt. Các phòng thường khác có hai đợt. Hạ hết đợt cuối giúp hồi 18% máu tối đa và 15 năng lượng. Bảng tên phòng sẽ đếm ngược **15 giây** trước khi quái xuất hiện lại từ đợt đầu. Trùm hồi sinh sau **30 giây**. Nhấn **Y** để đánh lại sớm, hoặc **F** để thu hết đồ khi phòng còn trống. Quái hồi sinh không khóa các lối đã mở và không xóa đồ rơi.

Thời gian chờ vẫn được tính khi bạn đi sang phòng khác hoặc thoát game. Khi quay lại sau thời hạn, bạn sẽ thấy đợt quái mới. Đồng hồ tạm dừng trong lúc chọn thẻ kỹ năng. Ở ải di tích có quà, đồng hồ chỉ chạy sau khi nhận quà.

Từ ô trên bên trái, bạn có thể đi phải rồi đi phải tiếp, hoặc rẽ xuống để vào ô giữa hàng dưới. Bạn cũng có thể xuống ngay từ đầu rồi rẽ phải. Cả ba đường đều dẫn tới phòng trùm ở góc dưới bên phải. Cấp gợi ý là thông tin để cân nhắc, bạn có thể đi sớm nếu đã mở đường.

Trước phòng trùm, bạn vào một trong hai **ải di tích**. Lần đầu dọn xong một ải di tích trong vùng, chọn một vũ khí EX đúng lớp hoặc một lõi di tích gắn vĩnh viễn. Phần thưởng này chỉ nhận một lần trong vùng. Nếu đóng bảng, nhấn E để mở lại. Lõi di tích không có trong lượt chọn thẻ khi lên cấp.

Sau khi hạ trùm, nhấn F nhặt đồ trước khi nhấn R về đầu vùng. Trả nhiệm vụ cho người hướng dẫn. Lúc này đường tắt ở góc đông bắc khu đầu đã mở và dẫn về phòng trùm. Cửa sang vùng kế tiếp nằm ở mép đông phòng trùm. Tiến độ được lưu riêng cho từng nhân vật.

| Vùng | Cấp khi vào / khi gặp trùm | Ví dụ đòn riêng | Bẫy |
|---|---|---|---|
| Rừng Xanh | 1 / 4 | Nanh trăng | Không có |
| Hang Cổ | 3 / 6 | Mưa tinh thể | Gai tinh thể |
| Ngục Lãng Quên | 5 / 8 | Xiềng ngục | Chông |
| Lâu Đài Bóng Tối | 7 / 10 | Ấn bóng tối | Ấn lửa tím |
| Đền Rồng | 9 / 12 | Hơi thở rồng | Dung nham |

Bẫy đổi từ màu xám sang vàng trước khi kích hoạt. Ra khỏi phạm vi vòng tròn hoặc lướt đúng lúc. Mỗi trùm có năm kiểu đánh. Vùng đỏ báo trước nơi chịu sát thương. Đứng trong khoảng trống ở giữa vành khăn hoặc tránh các vệt tia. Khi còn 55% máu trùm gọi viện binh, khi còn một nửa máu trùm vào trạng thái cuồng nộ. Sau khi trùm tung đòn, nếu bạn còn trong tầm và không bị tường chắn, một trong bốn phím **Z, X, H, N** sẽ hiện ra trong 1,55 giây. Bấm đúng gây sát thương bằng 16% máu tối đa của trùm hoặc kết liễu nếu trùm còn 20% máu trở xuống. Bấm sai mất lượt đó.

### Lớp nhân vật và vũ khí

| Lớp | Máu cấp 1 | Nội tại |
|---|---:|---|
| Cung thủ | 100 | Tăng 12% sát thương khi cách mục tiêu ít nhất 220 đơn vị |
| Chiến binh | 124 | Tăng 10% sát thương khi cách mục tiêu tối đa 90 đơn vị |
| Pháp sư | 100 | Đánh thường trúng quái hồi 3 năng lượng |
| Sát thủ | 108 | Đòn đầu trong 1,7 giây sau lướt tăng 25% sát thương |

Mỗi cấp tăng 12 máu tối đa. Tổng thưởng sát thương từ nội tại và thẻ theo điều kiện tối đa 50% trước chí mạng. Phím C hiển thị thông tin lớp, vũ khí, tầm và nhịp đánh. Đổi vũ khí thay đổi đòn thường. Ba chiêu chủ động mở tự động theo cấp. Rê chuột trên biểu tượng trong khoảng 0,4 giây hoặc nhấn P để xem mô tả.

| Lớp | K từ cấp 1 | U | O |
|---|---|---|---|
| Cung thủ | Bắn xuyên | Mưa lá thép, cấp 3 | Ưng nhật thực, cấp 7 |
| Chiến binh | Địa chấn | Lốc thép, cấp 3 | Phán quyết, cấp 6 |
| Pháp sư | Lửa sao | Lồng băng, cấp 4 | Tinh vân, cấp 8 |
| Sát thủ | Ảnh trảm | Bước màn đêm, cấp 2 | Vũ khúc nguyệt, cấp 7 |

Mỗi lớp chỉ dùng nhóm vũ khí của mình. Cung có kiểu bắn nhanh, bắn xuyên và băng. Kiếm có kiểu chém lan, trọng kiếm và kiếm lửa. Trượng dùng lửa, sét nối mục tiêu hoặc băng. Song đao có kiểu liên kích, độc hoặc tăng sát thương lên địch ít máu. Giáp từng cấp có thể kháng độc, băng, bóng tối, lửa hoặc thay đổi tốc độ. Bảng dưới ghi thông số khi chưa cầm vũ khí.

| Vũ khí | Tầm đánh | Khoảng nghỉ giữa đòn thường |
|---|---:|---:|
| Cung | 336 | 455 ms |
| Kiếm | 118 | 530 ms |
| Trượng | 362 | 560 ms |
| Song đao | 114 | 345 ms |

Nhấn I. Bên trái là 40 ô túi, bên phải là nhân vật và 8 ô trang bị. Lọc **Vũ khí** hoặc **Giáp**, chọn món và xem thay đổi công, thủ hoặc tốc độ. Chọn **Cầm vũ khí**, **Mặc giáp** hoặc **Trang bị**. Khi thay đồ, món cũ trở về túi. Chọn ô đang đeo bên phải và nhấn **Tháo trang bị** để cất món đó. Khi không cầm vũ khí, nhân vật dùng kiểu đánh mặc định của lớp.

Mỗi hai cấp nhân vật, mỗi lần đầu hạ một trùm và lần đầu dọn cả hai nhánh trong cùng một vùng đều cho một lõi, tối đa sáu lõi. Nhấn L để gắn vĩnh viễn. Mỗi loại nhận tối đa ba điểm, mỗi điểm cộng 2 công, 1 thủ hoặc 6 tốc độ.

**Thẻ kỹ năng (V).** Mỗi lần lên cấp hoặc lần đầu thắng trùm trong vùng, trận đấu tạm dừng để bạn chọn một trong ba thẻ. Bộ 16 thẻ gồm tám thẻ dùng chung và hai thẻ riêng cho mỗi lớp. Bạn chỉ nhận thẻ phù hợp và chưa gắn. Chọn bằng phím trái, phải hoặc chuột rồi xác nhận bằng Enter. Nếu đã gắn bốn thẻ, chọn ô cần thay bằng 1–4 hoặc nhấn H để giữ nguyên bộ thẻ. Hoạt ảnh xác nhận kết thúc trước khi trận đấu tiếp tục. Tải lại sẽ giữ nguyên lựa chọn đang chờ.

**Giao diện.** Nhấp các biểu tượng trên thanh dưới để mở túi, kho, bảng thẻ, lõi, bản đồ và các mục khác. Rê chuột để xem tên mục. Trong túi và kho, C chỉ cấp trang bị, x chỉ số lượng. Chọn món để xem chi tiết.

Kỹ năng K hồi trong 1,6 giây. Đòn thường vẫn dùng được trong lúc chờ. Lướt bằng Space tốn 25 thể lực, hồi trong 1,2 giây và miễn sát thương trong 0,2 giây. Các thanh dưới màn hình hiển thị thời gian còn lại.

## Kho riêng và trang bị rơi từ quái

Mỗi nhân vật có 40 ô túi, 8 ô đang đeo và 40 ô kho MySQL riêng. Nhấn I, chọn một ô túi rồi chọn Gửi kho để gửi cả chồng. Nhấn B, chọn ô kho rồi chọn Lấy cả chồng để rút. Tách chồng trước khi gửi nếu chỉ muốn cất một phần. Đồ đang đeo cần Tháo trước. Kho dùng được ở mọi vùng.

Nhấn F để nhặt món gần nhất. Sau khi dọn xong đợt cuối, F thu đồ ở cả phòng. Quái thường rơi 36% vũ khí, 23% giáp, 10% bình máu, 5% bình năng lượng hoặc 26% hổ phách. Trùm rơi 65% vũ khí, 35% giáp. Khi có đủ 40 vật rơi trên mặt đất, món tiếp theo sẽ vào túi nếu còn chỗ, hoặc tự đổi thành nửa giá bán niêm yết.

**Ghép vũ khí bằng G.** Dùng phím trái, phải để chọn mẫu rồi nhấn Enter. Lò rèn lấy ba vũ khí giống nhau, cùng bậc trong túi và kho, giữ nguyên món đang cầm. Mỗi lần ghép tăng 2 công, tối đa +6. Ví dụ, chín cung cùng loại ở bậc gốc cho ba cung +1, ghép tiếp thành một cung +2. Kết quả vào túi trước, khi túi đầy sẽ vào kho.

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

Có thể qua cổng để khám phá tự do. Cốt truyện tính lần hạ boss sau khi nhận đúng chương. Nếu đã hạ trước, quay lại phòng trùm. Khi còn thời gian chờ, bạn có thể nhấn Y để đánh lại ngay. Khi Dragon ngã xuống, chọn Tiếp tục rồi về gặp Sol để kết thúc truyện.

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

- Chạy `node backend/world-test.js` để kiểm tra các nhánh và cửa. Chạy `node backend/encounter-test.js` để thử bẫy, phản công, 25 đòn trùm và 11 kiểu tấn công của lính. Chạy `node backend/abilities-test.js` để kiểm tra 12 chiêu, phạm vi, vũ khí và hiệu ứng.
- Chạy `node backend/cards-test.js` để kiểm tra hiệu ứng thẻ, thay thẻ khi đủ bốn ô và điều kiện kích hoạt trên dữ liệu giả lập.
- Sau khi biên dịch, chạy `build/PixelQuest.exe --gallery` từ thư mục dự án để xuất ảnh từ bộ dựng hình vào `.deps/art-*.png`. Chế độ này chạy ngoại tuyến. Ảnh bốn lớp ghép các thời điểm thi triển và trúng đòn để so sánh hiệu ứng.
- Bản Windows cần có `sunset.png` cạnh tệp chạy. CMake tự sao chép ảnh khi biên dịch. Bản web nhúng ảnh vào `pixel.wasm`. Sau khi cập nhật máy chủ và bản web, nhấn Ctrl+F5 để tải lại.
