# Kiến trúc và giới hạn

```mermaid
sequenceDiagram
 participant C as Raylib
 participant W as Api worker
 participant E as Express
 participant D as SQL
 C->>W: action, version, x, y
 W->>E: JSON + JWT + key
 E->>D: BEGIN và khóa người dùng
 E->>D: kiểm tra phiên, receipt, owner, version
 E->>D: cập nhật hero và bảng liên quan
 E->>D: ghi receipt, COMMIT
 E-->>W: trạng thái chính thức
 W-->>C: future sẵn sàng
```

Một request đang chờ tại mỗi client. Game vẫn vẽ và xử lý di chuyển thông thường trên main thread. Khi bị từ chối phiên, worker thử refresh một lần. Không ghi token ra đĩa. Khi lỗi mạng, menu yêu cầu kết nối lại và đọc dữ liệu máy chủ. Save định kỳ 30 giây kể từ phản hồi trạng thái mới nhất. Giao dịch đồng bộ vị trí ngay. Phiên bản cũ bị từ chối và client tải lại.

Server tính sát thương, hồi chiêu, HP quái, vật rơi và phần thưởng. combat.step cập nhật vị trí theo thời gian máy chủ. Client gửi tick mỗi khoảng 240 ms trong vùng có quái nếu không bận. Bước mô phỏng giới hạn 500 ms. Quái tuần tra gần điểm sinh, phát hiện mục tiêu, đuổi trong vùng hoạt động, quay về hoặc hồi sinh sau 10 giây. Client nội suy phần hiển thị giữa các phản hồi. Đòn đánh được xét ở thời điểm nhận yêu cầu theo đoạn thẳng đến quái, tầm của lớp và các hình chữ nhật chắn đường. Không mô phỏng đường bay vật lý theo từng mili giây. Client vẫn điều khiển vị trí di chuyển và gửi sự kiện nhận đòn. Server chặn tọa độ ngoài bản đồ, trong vật cản và đòn không hợp lệ, nhưng chưa kiểm tra toàn bộ đường di chuyển giữa các lần gửi. Chưa phù hợp môi trường thi đấu.

Bản Windows dùng libcurl, std::async và future. Bản web dùng EM_JS, Promise, Fetch và emscripten_set_main_loop_arg. Hai bản dùng cùng model JSON và API. Khi build, world.json được chép cạnh exe hoặc nhúng vào WASM. Thay đổi bố cục bản đồ cần dựng lại cả hai bản. Sửa giá, tên và chỉ số trên dashboard áp dụng từ lần đọc trạng thái kế tiếp.

## Thành phần

```mermaid
flowchart LR
 UI[Raylib / Game] --> A[Api libcurl] & B[Browser Fetch]
 A & B --> E[Express router]
 D[Bootstrap và Chart.js] --> E
 E --> U[JWT và kiểm tra quyền]
 U --> G[game.js] & M[admin.js]
 G --> C[combat.js]
 G & M --> R[db.js / mysql2]
 R --> SQL[(MySQL 8.4)]
```

## Mô hình lớp

```mermaid
classDiagram
 class Game {
   +world
   +state
   +request()
   +poll()
   +update(dt)
   +scene()
   +hud()
 }
 class Mob {
   +x
   +y
   +hp
   +smooth(dt)
 }
 class Media {
   +sheet
   +tones
   +init()
   +draw()
   +close()
 }
 class Api {
   -token
   -refresh
   +request()
 }
 class Reply {
   +status
   +body
 }
 Game *-- Media
 Game *-- "0..*" Mob
 Game --> Api : Windows
 Api --> Reply
 Game --> Reply : Web
```

## Triển khai

```mermaid
flowchart TB
 subgraph Windows
  EXE[PixelQuest.exe] -->|HTTP| API[Node.js 127.0.0.1 port 3781]
  WEB[Chrome game /play/] -->|Fetch| API
  ADM[Browser admin /] -->|Fetch| API
  API -->|mysql2| SQL[(MySQL port 33493)]
  WB[Workbench pq_report] -->|SELECT| SQL
 end
```

Quy trình kiểm thử dùng port DB 33494 và API cổng động. MariaDB tùy chọn dùng 33491 và 33492, kho dữ liệu tách biệt. Mở ra Internet cần cấu hình TLS, chính sách CORS nếu tách tên miền, giới hạn tần suất theo tài khoản, giới hạn lưu receipt và đo tải. Bản bàn giao chỉ chạy cục bộ.

## Hoạt động chiến đấu

```mermaid
flowchart TD
 A[J hoặc K] --> B{Có mục tiêu?}
 B -- Không --> A
 B -- Có --> C[Hiệu ứng tấn công rồi POST action]
 C --> D{Đúng người chơi, version, vùng, tầm, đường ngắm, MP và thời gian?}
 D -- Không --> E[Rollback và báo lỗi]
 D -- Có --> F[Trừ máu]
 F --> G{HP bằng 0?}
 G -- Không --> H[Ghi encounter]
 G -- Có --> I[Thưởng, cập nhật quest, vật rơi và thời điểm hồi sinh]
 I --> H
 H --> J[Commit, gửi trạng thái về UI]
```

## Trạng thái nhiệm vụ

```mermaid
stateDiagram-v2
 [*] --> AVAILABLE
 AVAILABLE --> IN_PROGRESS : accept tại Keeper
 IN_PROGRESS --> COMPLETED : kills đạt goal
 COMPLETED --> CLAIMED : claim và commit
 CLAIMED --> [*]
```

