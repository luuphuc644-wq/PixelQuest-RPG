Discovery: no Git repository. GCC 16.2, Ninja, CMake 4.4, Node 26.8, XAMPP MariaDB 10.4.32. Raylib and JSON missing.
Phase 1 PASS cmake -S game-client -B build -G Ninja and cmake --build build. GUI NOT RUN. backend/local.js isolated MariaDB connection PASS.
Phase 2 PASS backend/db.js, database/schema.sql and seed.sql. PQ_TEST=1 node backend/local.js twice-migrated schema with 5 quests.
Phase 3-4 backend/server.js test.js PASS isolated register/login/refresh and creation via HTTP. Next game actions.
Phases 5-9 API PASS node backend/local.js with PQ_TEST=1. game.js, world.json, test.js. Tested collision, ownership, combat and reward replay, shop, reload, conflict. Client in progress.
Client main.cpp ui.hpp api.hpp build FAIL Win32 name collision, fixed include aliases, cmake --build build PASS. Next GUI smoke.
GUI FAIL DLL entry point. Added runtime.ps1. PQ_GUI=1 PQ_TEST=1 node backend/local.js PASS C++ login/load/100 frames incl bag, quests and forest render. Single FPS sample unreliable. Next admin integration.
Phase 11 backend/admin.js and admin-dashboard: node --check dashboard.js PASS, backend/test.js PASS admin edits, audit and lock. Next local runtime and concurrent replay.
Local Play launcher PASS using disposable LOCALAPPDATA. DLLs copied from toolchain. Concurrent duplicate purchase PASS. Static terrain cache 60.32 FPS over 180 steady frames. Pickup/sort initial test FAIL missing action branch. Fixed and rerunning.

## Trạng thái bàn giao

- PASS build Windows với CMake và Ninja, khởi động bằng node backend/local.js play --smoke trên thư mục dữ liệu tạm, MariaDB dừng sạch.
- PASS bản cuối với PQ_TEST=1 PQ_GUI=1 node backend/local.js. Test HTTP, phân quyền, mua đồng thời, chống cấp thưởng và nhặt lặp, túi, lưu lại, client đăng nhập/tải/chuyển cổng được xác nhận ở server. 59.98 FPS trung bình 180 frame sau tải trên Intel UHD, chỉ là phép đo ngắn. Xem TEST_CASES.md.
- Tài liệu README, ARCHITECTURE, DATABASE, API, openapi.json, TEST_CASES. Mã triển khai khác một số đề xuất gốc. Giữ nguyên PLAN.md.
- NOT RUN Oracle MySQL, phiên chơi dài, kiểm thử thủ công toàn bộ thao tác UI admin và game, mất mạng thực, build trên máy sạch. Không có Git tại lúc khảo sát. Không commit hoặc deploy.
- Còn thiếu so với kế hoạch đầy đủ gồm các lớp và bản đồ mở rộng, chuyển động sprite sheet đa trạng thái, âm thanh, cây kỹ năng, nhiều ô trang bị, kiểm tra đường đạn phía server, quản lý nội dung nâng cao, bộ tài liệu đồ án đầy đủ và WebAssembly. Tiếp theo nên kiểm thử MySQL riêng, hành trình bằng bàn phím và hoàn thiện animation.
Expansion 1: Oracle 8.4.5 ZIP, Play-MySQL.cmd. Windows Unicode monitor failed, no-monitor and pinned RSA key fixed startup. Tests passed but server shutdown exception. Retesting pool cleanup.
Oracle 8.4.5 PASS all original API tests and clean shutdown after pool.end. Emscripten 4.0.20 compiled all seven Raylib objects. Added additive schema, maps and class catalog.
Expansion 2 PASS Oracle HTTP classes, talents, gates and server range, zone and wall checks. New backend/combat.js. Client sprite sheet, audio and expanded menus in progress.
Windows expansion build FAIL PlaySound macro. Undefine after curl include. Build PASS.
GUI MySQL expansion PASS 52.06 FPS during web compilation, audio initialized. Web build PASS after embedding JSON in C++ to avoid batch packager path failure. Next keyboard test.
Web test initial FAIL HEAPF32 missing. Exported to support miniaudio. Chrome headless PASS admin catalog, keyboard login + d + save and reload 1360 to 1518 on MariaDB.
Oracle 8.4.5 PASS eight equipment slots, selling, dragon, new quest/item, map access, shop and monster edits, admin audit. Next Workbench reports and MySQL Web.
Read-only reports PASS on Oracle with pinned public key, browser login, movement 1360 to 1522, reload PASS. Updated render interpolation and omitted receipts for ticks. Final builds pending.

## Kết quả sau mở rộng · 13/12/2026

Mục này thay thế các giới hạn cũ đã xử lý ở trên.

- PASS cmake --build build, build-web.ps1 và kiểm tra cú pháp backend. Tạo game-client/media.hpp, web.hpp, web/, mở rộng main.cpp, ui.hpp, world.json, thêm combat.js và danh mục SQL. Có Play-MySQL.cmd và Play-Web.cmd. Play.cmd giữ chế độ cũ.
- PASS PQ_DB=mysql PQ_TEST=1 PQ_GUI=1 PQ_WEB=1 node backend/local.js trên MySQL 8.4.5 ZIP. Tất cả các nhóm kiểm thử chi tiết ghi trong TEST_CASES. Trang admin nạp được trên Chrome. Tài khoản báo cáo chạy được truy vấn SQL, không đọc users.
- FAIL lần thử web đầu do thiếu HEAPF32 và lần thử pq_report đầu thiếu RSA key. Đã khắc phục, chạy lại PASS. Các lần đếm khung trước bỏ qua lúc đang chờ tick, không dùng làm benchmark. Sau chỉnh đếm mọi khung hình, chạy lại PQ_DB=mysql PQ_TEST=1 PQ_GUI=1 node backend/local.js PASS, khoảng 60 FPS trong cảnh rừng. Âm thanh khởi tạo và đóng được.
- Hồ sơ đồ án Markdown tại BAO_CAO.md, GDD, SRS, USE_CASE, ARCHITECTURE, API, DATABASE, TEST_CASES. Đã kiểm tra đường dẫn tương đối và JSON. Thiếu thông tin cá nhân, biểu mẫu trường. Không commit, không deploy.
- NOT RUN cài hoặc mở Workbench GUI, kiểm thử toàn bộ bằng tay, thu âm, đo tải dài hạn, khôi phục backup và chạy trên máy sạch. Server xét đoạn thẳng, khoảng cách và tường theo vị trí quái do server mô phỏng, chưa có xác thực liên tục đường di chuyển hoặc chống gian lận toàn diện. Hai kho MariaDB và MySQL tách biệt. Bước tiếp theo nếu triển khai công khai là xác thực di chuyển, đo tải, kiểm tra backup và thiết lập HTTPS.
