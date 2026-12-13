# MASTER PLAN — PixelQuest RPG

> Kế hoạch phát triển game 2D C++ có Backend, MySQL và Admin Dashboard dành cho Codex.

## 1. Vai trò và nhiệm vụ của Codex

Bạn là Senior Game Developer, Software Architect, Backend Developer, Database Engineer, UI/UX Designer và QA Engineer. Hãy phân tích, thiết kế, triển khai, kiểm thử và hoàn thiện game Pixel Art 2D RPG có backend và cơ sở dữ liệu thực tế. Không chỉ tạo giao diện minh họa; các chức năng chính phải hoạt động và liên kết với nhau.

Nếu repository đã có mã nguồn, đọc `AGENTS.md` (nếu có), README, cấu hình build, `git status` và mã nguồn liên quan trước khi chỉnh sửa. Giữ lại các chức năng đang hoạt động, không tự ý ghi đè thay đổi của người dùng. Điều chỉnh kế hoạch theo cấu trúc thực tế của repository và ghi lại các quyết định.

## 2. Tổng quan dự án

| Hạng mục              | Yêu cầu                                          |
| --------------------- | ------------------------------------------------ |
| Tên dự án             | PixelQuest RPG                                   |
| Thể loại              | 2D Action RPG, top-down                          |
| Phong cách            | Pixel Art 32-bit, Fantasy                        |
| Chế độ                | Single player kết nối backend                    |
| Nền tảng chính        | Windows                                          |
| Nền tảng mở rộng      | Web Browser qua WebAssembly                      |
| Game client           | C++17 hoặc C++20, Raylib                         |
| Backend               | Node.js LTS, Express, REST API                   |
| Database              | MySQL                                            |
| Admin                 | HTML, CSS, JavaScript, Bootstrap 5, Chart.js     |
| Độ phân giải thiết kế | 1280 × 720                                       |
| Hiệu năng mục tiêu    | 60 FPS trên cấu hình đáp ứng yêu cầu; đo thực tế |
| Quản lý mã nguồn      | Git/GitHub                                       |

Người chơi đăng ký, đăng nhập, tạo nhân vật, chọn nghề nghiệp, khám phá thế giới, chiến đấu, thu thập vật phẩm, tăng cấp, hoàn thành nhiệm vụ và lưu tiến trình vào database. MVP ưu tiên Archer, hai bản đồ và một vòng gameplay hoàn chỉnh. Không triển khai multiplayer thời gian thực hoặc thanh toán tiền thật trong MVP.

## 3. Công nghệ

- Game: C++, Raylib, CMake, MSYS2 UCRT64/MinGW-w64 hoặc toolchain tương thích; nlohmann/json; libcurl cho HTTP desktop; Tiled Map Editor, JSON Tilemap; Pixelorama/Aseprite (tùy chọn).
- Backend: Node.js LTS, Express, mysql2 connection pool, Zod hoặc tương đương, Argon2id/bcrypt, JWT, Helmet, rate limiting, logging, Swagger/OpenAPI.
- Database: MySQL, migration, transaction, foreign key, index, seed data; MySQL Workbench/phpMyAdmin tùy chọn.
- Admin: HTML5, CSS3, JavaScript, Bootstrap 5, Chart.js, Fetch API.
- Công cụ: VS Code, Codex, Git, GitHub, Postman; Docker Compose tùy chọn.
- Web: Emscripten/WebAssembly và Emscripten Fetch API hoặc JavaScript Fetch Bridge; không giả định libcurl desktop hoạt động nguyên trạng trong trình duyệt.

Kiểm tra phiên bản và đường dẫn công cụ hiện có trước khi chọn dependency. Ghim phiên bản phụ thuộc tương thích, lưu lockfile. Không tự ý cài công cụ hệ thống.

## 4. Kiến trúc

```mermaid
flowchart TD
    G[Game client C++ / Raylib] -->|REST API / JSON| B[Express backend]
    A[Admin dashboard] -->|REST API / JSON| B
    B --> M[Authentication / RBAC / Validation]
    M --> S[Business services]
    S --> R[Repositories / Transactions]
    R --> D[(MySQL)]
```

Ba tầng: Presentation (game, admin); Business Logic (Auth, Player, Character, Inventory, Combat, Quest, Shop, Save, Admin); Data Access (repository, connection pool, transaction, migration, backup/restore).

Game client không kết nối MySQL trực tiếp. Backend xác thực mọi thao tác tài khoản, quyền sở hữu nhân vật và thay đổi tài sản trong game. Client chịu trách nhiệm render, input, animation và phản hồi gameplay. Server là nguồn dữ liệu chính thức của Gold, EXP, vật phẩm, nhiệm vụ và giao dịch.

## 5. Cấu trúc thư mục đề xuất

```text
PixelQuest-RPG/
├── game-client/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── core/
│   │   ├── entities/
│   │   ├── systems/
│   │   ├── scenes/
│   │   ├── network/
│   │   └── ui/
│   ├── src/
│   │   ├── main.cpp
│   │   ├── core/
│   │   ├── entities/
│   │   ├── systems/
│   │   ├── scenes/
│   │   ├── network/
│   │   └── ui/
│   ├── assets/
│   │   ├── characters/
│   │   ├── enemies/
│   │   ├── maps/
│   │   ├── tilesets/
│   │   ├── items/
│   │   ├── weapons/
│   │   ├── effects/
│   │   ├── fonts/
│   │   ├── sounds/
│   │   └── music/
│   ├── config/
│   └── tests/
├── backend/
│   ├── src/
│   │   ├── config/
│   │   ├── controllers/
│   │   ├── routes/
│   │   ├── services/
│   │   ├── repositories/
│   │   ├── middlewares/
│   │   ├── validators/
│   │   ├── utils/
│   │   ├── app.js
│   │   └── server.js
│   ├── tests/
│   ├── package.json
│   └── .env.example
├── admin-dashboard/
│   ├── index.html
│   ├── login.html
│   ├── dashboard.html
│   ├── players.html
│   ├── items.html
│   ├── quests.html
│   ├── css/
│   └── js/
├── database/
│   ├── schema.sql
│   ├── seed.sql
│   └── migrations/
├── docs/
│   ├── GDD.md
│   ├── PLAN.md
│   ├── PROGRESS.md
│   ├── ARCHITECTURE.md
│   ├── API.md
│   ├── DATABASE.md
│   ├── USE_CASE.md
│   └── TEST_CASES.md
├── scripts/
├── .gitignore
├── AGENTS.md
└── README.md
```

Nếu repository đã tổ chức hợp lý, không di chuyển file hàng loạt chỉ để giống cây thư mục này.

## 6. Tài khoản và xác thực

### Đăng ký

Username, email, password, confirm password. Kiểm tra trường bắt buộc, định dạng email, độ dài mật khẩu, username/email trùng; băm mật khẩu trước khi lưu. Dùng unique constraint để xử lý cả yêu cầu đồng thời. Trả thông báo thành công hoặc lỗi rõ ràng.

### Đăng nhập và quản lý tài khoản

- Đăng nhập username hoặc email; kiểm tra mật khẩu và trạng thái tài khoản ở server.
- Access token ngắn hạn, refresh token rotation; lưu hash refresh token ở server, thu hồi khi đăng xuất.
- Xem thông tin tài khoản, đổi mật khẩu, đăng xuất, làm mới phiên đăng nhập.
- Phân quyền Player/Admin; khóa/mở tài khoản và thu hồi phiên khi cần.
- Đăng nhập thành công chuyển tới lựa chọn nhân vật.
- Không lưu mật khẩu dạng văn bản thuần trong database, JSON, log hoặc mã nguồn.

## 7. Nhân vật

Mỗi tài khoản tối đa 3 nhân vật ở phiên bản đầu.

| Class    | Đặc điểm            | Vũ khí   |
| -------- | ------------------- | -------- |
| Warrior  | HP và phòng thủ cao | Kiếm     |
| Archer   | Tấn công tầm xa     | Cung     |
| Mage     | Sát thương phép     | Gậy phép |
| Assassin | Tốc độ, chí mạng    | Dao găm  |

Chỉ số: Level, EXP, HP/Max HP, MP/Max MP, Stamina, Attack, Defense, Strength, Agility, Intelligence, Critical Rate, Movement Speed, Gold, điểm thuộc tính chưa dùng.

Tạo, đặt tên, lựa chọn, xóa nhân vật có xác nhận, tăng cấp, cộng điểm thuộc tính, hồi phục HP/MP, thay đổi trang bị và lưu vị trí. Backend kiểm tra giới hạn nhân vật, tên, class, quyền sở hữu, điểm còn lại. Triển khai Archer trước; class khác là phần mở rộng.

## 8. Điều khiển và game loop

| Phím    | Chức năng          |
| ------- | ------------------ |
| W/A/S/D | Di chuyển 4 hướng  |
| Shift   | Chạy nhanh         |
| Space   | Dash/né tránh      |
| J       | Tấn công thường    |
| K       | Kỹ năng            |
| E       | Tương tác NPC      |
| I       | Túi đồ             |
| C       | Thông tin nhân vật |
| Q       | Nhiệm vụ           |
| M       | Bản đồ             |
| F       | Nhặt vật phẩm      |
| Esc     | Tạm dừng           |
| 1–4     | Kỹ năng nhanh      |

Delta time, collision detection, camera theo dõi nhân vật, giới hạn bản đồ, cooldown, stamina. Chuẩn hóa vector di chuyển chéo để tránh tăng tốc. Tách update và render, tránh xử lý gameplay khi đang nhập văn bản hoặc mở menu có khóa input.

## 9. Animation và tài nguyên

Animation State Machine: Idle, Walk, Run, Attack, Skill, Dash, Hurt, Death, Interact, Use Item. Hỗ trợ sprite sheet, frame count, frame duration, loop/non-loop và hướng nhân vật. Có quy tắc ưu tiên trạng thái, không để animation di chuyển ghi đè Death/Attack khi không phù hợp.

Resource Manager tải texture/sound một lần, giải phóng đúng vòng đời, sử dụng RAII. Dùng placeholder có giấy phép phù hợp nếu chưa có asset; ghi nguồn và giấy phép trong tài liệu asset. Không tuyên bố đã có art chính thức khi chỉ dùng placeholder.

## 10. Combat System

Tấn công cận chiến/tầm xa, projectile, hitbox/hurtbox, sát thương vật lý/phép, chí mạng, phòng thủ, cooldown, số sát thương, thanh HP quái, phần thưởng, tử vong và hồi sinh.

Công thức cơ bản: `Damage = max(1, Attack - Defense)`; sau đó mở rộng modifier, critical và phép. Burn, Poison, Slow, Stun ở giai đoạn mở rộng.

Client xử lý phản hồi trực quan. Backend tính phần thưởng từ danh mục quái và phiên chiến đấu, không nhận số EXP/Gold tùy ý. Phiên combat gắn với nhân vật, map, encounter, trạng thái và ID duy nhất; kiểm tra thứ tự hành động, cooldown, điều kiện chiến đấu trong phạm vi mô hình server có thể xác minh. Chỉ hoàn tất và cấp thưởng một lần bằng transaction. Với chiến đấu mô phỏng chủ yếu phía client, không tuyên bố chống gian lận tuyệt đối; ghi rõ giới hạn và hướng nâng cấp server-authoritative.

## 11. Quái vật và AI

| Quái vật    | Level đề xuất |
| ----------- | ------------: |
| Slime       |             1 |
| Goblin      |             3 |
| Wolf        |             5 |
| Skeleton    |             8 |
| Orc         |            12 |
| Dark Knight |            20 |
| Dragon Boss |            30 |

State machine: Idle → Patrol → Detect Player → Chase → Attack; Hurt/Death; Death → Drop Loot; Return/Respawn theo điều kiện. Phát hiện theo phạm vi, giới hạn vùng hoạt động, trở về spawn nếu người chơi đi quá xa, hồi sinh theo cấu hình, loot table, EXP. Boss nhiều giai đoạn ở phần mở rộng. MVP có ít nhất 3 loại quái.

## 12. Bản đồ và thế giới

Starter Village, Green Forest, Ancient Cave, Forgotten Dungeon, Dark Castle, Dragon Temple. MVP hoàn thiện Starter Village và Green Forest.

Tilemap gồm Ground, Decoration, Collision, Objects, NPC, Enemy Spawn, Portal. Hỗ trợ chuyển map, spawn point, khu vực an toàn, shop, NPC, minimap. Validate map ID và vị trí hợp lệ ở server khi lưu. Không cho nhân vật spawn vào vùng collision. Sử dụng map JSON và cấu hình dữ liệu thay cho hardcode toàn bộ tọa độ.

## 13. Inventory

40 ô, có thể mở rộng. Nhặt, di chuyển ô, sắp xếp, gộp/tách stack, sử dụng, trang bị/tháo, vứt, bán, kiểm tra túi đầy, tooltip.

Loại: Weapon, Armor, Potion, Material, Quest Item, Accessory, Food. Rarity: Common, Uncommon, Rare, Epic, Legendary. Kiểm tra stack limit, số lượng nguyên dương, quyền sở hữu, slot, item type. Backend xử lý thay đổi bằng transaction khi cần. Không mất hoặc nhân đôi vật phẩm khi request lỗi hoặc gửi lặp.

## 14. Equipment

Slot: Head, Chest, Legs, Boots, Main Weapon, Off-hand, Ring, Necklace. Mỗi item có tên, loại, rarity, level/class yêu cầu, Attack/Defense/HP/MP Bonus, giá mua/bán. Tính lại chỉ số sau khi thay trang bị; cập nhật inventory và equipment nguyên tử; xử lý trường hợp inventory đầy. Mỗi item instance chỉ ở một vị trí hợp lệ.

## 15. NPC và nhiệm vụ

NPC: Merchant, Blacksmith, Healer, Quest Master, Village Guard, Skill Trainer. Hệ thống hội thoại, lựa chọn và điều kiện tương tác.

Quest: tiêu diệt quái, thu thập item, nói chuyện NPC, khám phá map, đánh boss, chuỗi nhiệm vụ. Trạng thái `AVAILABLE`, `IN_PROGRESS`, `COMPLETED`, `CLAIMED`.

Ví dụ Protect the Village: tiêu diệt 5 Slime, thưởng 100 EXP, 50 Gold, 2 Health Potion. Backend quản lý objective, cập nhật tiến độ từ sự kiện hợp lệ, kiểm tra nhiệm vụ đã hoàn thành và cấp thưởng một lần trong transaction. MVP ít nhất 5 nhiệm vụ.

## 16. Shop

Mua/bán vật phẩm, kiểm tra số dư, số lượng, điều kiện mua, túi đồ, lịch sử giao dịch. Các loại cửa hàng: trang bị, thuốc, nguyên liệu. Giá lấy từ server, không tin giá do client gửi. Transaction cập nhật Gold, inventory và lịch sử đồng thời; rollback khi lỗi. Chỉ dùng Gold ảo, không có thanh toán tiền thật.

## 17. Lưu tiến trình

Lưu Level/EXP, HP/MP, Gold, map ID, vị trí X/Y, inventory, equipment, quest progress, skill, thời gian chơi và lần đăng nhập gần nhất.

- Auto save mỗi 30 giây (cấu hình được), khi chuyển map và thoát game đúng quy trình.
- Load game, tiếp tục phiên, xử lý mất mạng, timeout và retry giới hạn.
- Giao dịch quan trọng lưu ngay tại server, không chờ auto save.
- Save API chỉ nhận trường cho phép, ví dụ vị trí hợp lệ; không nhận Gold/EXP/inventory tùy ý từ client.
- Dùng version/optimistic locking, trả conflict khi dữ liệu cũ ghi đè dữ liệu mới; tải lại trạng thái chính thức trước khi thử lại.
- Khi offline, hiển thị trạng thái mất kết nối, không giả báo đã lưu; không cho thực hiện giao dịch online không thể xác nhận.

## 18. Database MySQL

Tên database đề xuất: `pixelquest_db`.

| Bảng              | Chức năng chính                             |
| ----------------- | ------------------------------------------- |
| roles             | Phân quyền                                  |
| users             | Tài khoản, password hash, trạng thái        |
| refresh_tokens    | Phiên đăng nhập và thu hồi token            |
| character_classes | Danh mục nghề                               |
| characters        | Nhân vật, owner, class, level, EXP, Gold    |
| character_stats   | Chỉ số cơ sở/điểm thuộc tính                |
| maps              | Danh mục bản đồ                             |
| enemies           | Danh mục quái, chỉ số                       |
| enemy_spawns      | Vị trí sinh quái                            |
| loot_tables       | Cấu hình phần thưởng                        |
| items             | Danh mục vật phẩm                           |
| inventories       | Túi đồ của nhân vật                         |
| inventory_items   | Vật phẩm/stack trong túi                    |
| equipment         | Vật phẩm đang trang bị                      |
| skills            | Danh mục kỹ năng                            |
| character_skills  | Kỹ năng của nhân vật                        |
| npcs              | NPC, map, vị trí                            |
| quests            | Danh mục nhiệm vụ                           |
| quest_objectives  | Điều kiện nhiệm vụ                          |
| quest_rewards     | Phần thưởng                                 |
| character_quests  | Trạng thái và tiến độ nhiệm vụ              |
| shops             | Danh mục cửa hàng                           |
| shop_items        | Vật phẩm và giá bán                         |
| transactions      | Lịch sử giao dịch                           |
| game_saves        | Map, vị trí, version, dữ liệu lưu được phép |
| combat_sessions   | Phiên chiến đấu, trạng thái cấp thưởng      |
| login_logs        | Nhật ký đăng nhập                           |
| audit_logs        | Nhật ký quản trị                            |

### Quan hệ và ràng buộc

- roles 1–N users; users 1–N characters, refresh_tokens, login_logs; character_classes 1–N characters.
- characters 1–1 character_stats, inventories, game_saves; inventories 1–N inventory_items; items 1–N inventory_items.
- characters 1–N equipment, character_skills, character_quests, transactions, combat_sessions; liên kết danh mục tương ứng.
- maps 1–N enemy_spawns, npcs; enemies 1–N enemy_spawns, loot_tables; quests 1–N quest_objectives, quest_rewards; shops 1–N shop_items.
- PK, FK, UNIQUE, NOT NULL, CHECK khi phù hợp, created_at/updated_at, index trên FK và truy vấn phổ biến. Unique `(inventory_id, slot_index)`, `(character_id, equipment_slot)`, `(character_id, quest_id)`.
- Gold và số lượng dùng số nguyên, không âm; tránh float cho tiền. Dùng transaction và row locking phù hợp khi cập nhật đồng thời.
- Chuẩn hóa đến 3NF khi phù hợp. Xác định một nguồn dữ liệu chính thức cho mỗi thuộc tính; không lưu trùng toàn bộ inventory/Gold vào game_saves.
- Migration có thứ tự, seed có thể chạy lại an toàn, dữ liệu demo không chứa secret. Tạo ERD và data dictionary từ schema thực tế. Nếu quest có nhiều objective, bổ sung bảng tiến độ từng objective thay vì nhét dữ liệu khó kiểm soát.

## 19. REST API

Prefix `/api/v1`. Dùng JSON, validation, phân quyền, error handler thống nhất và OpenAPI. Các API dưới đây là hợp đồng đề xuất; cập nhật tài liệu nếu thay đổi.

### Authentication

```http
POST /auth/register
POST /auth/login
POST /auth/logout
POST /auth/refresh
POST /auth/change-password
GET  /auth/me
```

### Character

```http
GET    /characters
POST   /characters
GET    /characters/:id
DELETE /characters/:id
POST   /characters/:id/allocate-stats
```

### Inventory và equipment

```http
GET  /characters/:id/inventory
POST /characters/:id/inventory/use
POST /characters/:id/inventory/move
POST /characters/:id/inventory/split
POST /characters/:id/inventory/discard
GET  /characters/:id/equipment
POST /characters/:id/equipment/equip
POST /characters/:id/equipment/unequip
```

### Combat

```http
POST /combat/start
POST /combat/action
POST /combat/finish
GET  /combat/:sessionId
```

### Quest

```http
GET  /quests
GET  /characters/:id/quests
POST /characters/:id/quests/:questId/accept
POST /characters/:id/quests/:questId/claim
```

### Shop và Save

```http
GET  /shops
GET  /shops/:id/items
POST /shops/:id/buy
POST /shops/:id/sell
GET  /characters/:id/save
POST /characters/:id/save
```

### Admin

```http
GET   /admin/dashboard
GET   /admin/users
PATCH /admin/users/:id/status
GET   /admin/characters
GET   /admin/transactions
GET   /admin/logs
POST  /admin/items
PATCH /admin/items/:id
POST  /admin/quests
PATCH /admin/quests/:id
POST  /admin/enemies
PATCH /admin/enemies/:id
```

Mở rộng CRUD shops, maps và nội dung sau MVP; không xóa cứng danh mục đang được tham chiếu nếu làm hỏng dữ liệu.

### System

```http
GET /health
GET /ready
```

### Quy ước hợp đồng API

- Thành công: `{"data": {...}}`; lỗi: `{"error":{"code":"VALIDATION_ERROR","message":"...","details":[]},"requestId":"..."}`.
- HTTP 200/201/204 khi thành công; 400 dữ liệu sai, 401 chưa xác thực, 403 không có quyền, 404 không tìm thấy, 409 xung đột, 429 quá giới hạn, 500 lỗi nội bộ.
- Danh sách admin có pagination, search/filter; giới hạn page size.
- Request giao dịch quan trọng hỗ trợ `Idempotency-Key` gắn với tài khoản, endpoint và payload; lưu kết quả cùng transaction, từ chối cùng key với payload khác.
- API ownership lấy user ID từ token, không tin user ID tùy ý từ request.
- Ví dụ login: `POST /api/v1/auth/login` với `{"identifier":"player01","password":"<password>"}`; trả access token, refresh token theo cơ chế đã chọn và thông tin user không chứa hash.
- Ví dụ mua: `POST /api/v1/shops/1/buy` với `{"characterId":12,"itemId":5,"quantity":2}`; server kiểm tra giá, số dư, tồn kho và trả trạng thái mới.

## 20. Tích hợp Backend với C++

Network Manager gồm HttpClient, ApiClient, AuthService, TokenManager, CharacterService, InventoryService, QuestService, SaveService, NetworkQueue.

Luồng: Game UI → C++ Service → HTTP Request → Controller → Business Service → Repository → MySQL → JSON Response → Game UI.

- libcurl trên Windows, nlohmann/json để parse JSON; xử lý status code và malformed response.
- Worker thread/async queue để không khóa game loop; cập nhật trạng thái giao diện trên main thread; không gọi Raylib từ worker thread.
- Timeout, trạng thái kết nối, hủy request khi phù hợp, retry giới hạn; không tự retry giao dịch nếu không có idempotency.
- RAII cho tài nguyên; shutdown worker đúng quy trình; cấu hình base URL ngoài mã nguồn.
- Token không ghi log; desktop ưu tiên lưu trong bộ nhớ hoặc kho bí mật hệ điều hành nếu cần duy trì phiên.
- Tách interface transport để hỗ trợ WebAssembly sau này.

## 21. Giao diện game

Loading, Main Menu, Login, Register, Character Selection, Character Creation, Gameplay, Inventory, Equipment, Skill Tree, Quest Log, Shop, World Map, Pause, Settings, Game Over, Victory.

HUD gồm HP/MP/Stamina, avatar, level/EXP, Gold, hotbar, minimap, nhiệm vụ hiện tại. Phong cách Fantasy Pixel Art, chữ dễ đọc, button hover/pressed, loading/error state. Hỗ trợ fullscreen, độ phân giải, âm lượng. Dùng virtual resolution hoặc scaling phù hợp. Với asset pixel art, ưu tiên lọc nearest-neighbor nếu phù hợp.

## 22. Admin Dashboard

- Login admin, dashboard, tổng tài khoản/nhân vật, tài khoản bị khóa, giao dịch, phân bố level/class, biểu đồ đăng ký và hoạt động.
- Chỉ gọi người chơi “hoạt động gần đây” dựa trên timestamp/phiên có định nghĩa rõ; không giả số người online realtime.
- Quản lý tài khoản, nhân vật, vật phẩm, nhiệm vụ, quái, cửa hàng, map, giao dịch và nhật ký.
- Tìm kiếm, lọc, phân trang, xác nhận thao tác, lỗi và loading state.
- Phân quyền bắt buộc tại backend; không chỉ ẩn nút ở frontend. Không hiển thị password/password hash. Ghi audit log khi admin thay đổi dữ liệu.
- Admin MVP: đăng nhập, dashboard số liệu thực, danh sách user, khóa/mở user, quản lý item/quest cơ bản.

## 23. Bảo mật và tính toàn vẹn

Password hashing; JWT ngắn hạn; refresh token rotation; RBAC; ownership; validation; parameterized SQL; rate limiting; Helmet; CORS allowlist; HTTPS khi public; request size limit; environment variables; audit logging; transaction; idempotency; chống nhận thưởng nhiều lần, nhân đôi item, giá giả và số lượng âm.

Không hardcode DB password/JWT secret/admin credentials. Tạo `.env.example` chỉ chứa placeholder, bỏ `.env` khỏi Git. Cấu hình dự kiến `PORT`, `DB_HOST`, `DB_PORT`, `DB_NAME`, `DB_USER`, `DB_PASSWORD`, `JWT_ACCESS_SECRET`, `JWT_REFRESH_SECRET`, `CORS_ORIGINS`. Dùng database user quyền tối thiểu. Không log token, password hoặc nội dung nhạy cảm. Nếu admin dùng cookie, đặt HttpOnly/Secure/SameSite phù hợp và có CSRF protection khi cần. Không cho CORS wildcard đi kèm credentials.

Xác minh yêu cầu giao dịch ở server. Ghi rõ giới hạn chống gian lận của single player có combat client-side. Không triển khai anti-cheat cấp hệ điều hành trong MVP.

## 24. Kiểm thử

### Unit test

Character stats, damage calculation, level system, inventory, quest, auth, business services; dùng test framework C++ phù hợp và test runner Node.js.

### Integration test

- Register → Login → Create Character → Load Game.
- Combat → Receive Reward → Level Up.
- Quest → Claim Reward; claim lặp không cấp thưởng lần hai.
- Shop → Purchase → Inventory → Equip; không đủ Gold/túi đầy phải rollback.
- Save → Logout → Login → Load lại trạng thái.
- Admin → Lock Account → Phiên bị vô hiệu hóa theo thiết kế.

### Security test

SQL injection, token hết hạn, thiếu quyền, nhân vật của tài khoản khác, số lượng âm/overflow, giá giả, nhận thưởng nhiều lần, giả chỉ số, request đồng thời, refresh token đã thu hồi.

### Performance và lỗi

Đo FPS, memory, texture loading, API latency, database query; thử backend tắt, mất mạng, timeout, JSON lỗi. Test concurrency bằng database test riêng, không chạy destructive test trên dữ liệu thật.

Chỉ đánh dấu PASS khi chạy thực tế; lưu command, kết quả và blocker trong PROGRESS.md. Không tạo kết quả giả.

## 25. Lộ trình và tiêu chí nghiệm thu từng Phase

### Phase 1 — Project Initialization

- [ ] Đọc repository, git status, kiểm tra compiler, CMake, Raylib, Node.js, MySQL.
- [ ] Tạo/cập nhật docs/PLAN.md, docs/PROGRESS.md, AGENTS.md và README.
- [ ] Thiết lập cấu trúc, .gitignore, CMake, mở cửa sổ Raylib đầu tiên hoặc giữ game hiện có.
- Nghiệm thu: build client thành công, cửa sổ mở được nếu môi trường hỗ trợ GUI; nếu không, ghi rõ chưa kiểm chứng GUI.

### Phase 2 — Backend Foundation

- [ ] Express app, config, database pool, migration, seed, validation, error handler, Swagger, health/ready.
- Nghiệm thu: server chạy, migration thành công, health/ready phản ánh chính xác trạng thái database.

### Phase 3 — Authentication

- [ ] Đăng ký/đăng nhập/logout/refresh, hash, RBAC, UI C++, API client async.
- Nghiệm thu: tài khoản được tạo trong MySQL, đăng nhập từ game bằng API, lỗi sai mật khẩu/username trùng xử lý đúng.

### Phase 4 — Character System

- [ ] Tạo/chọn/xóa nhân vật, class, chỉ số, ownership.
- Nghiệm thu: tạo Archer, tải danh sách nhân vật của đúng user, chặn truy cập chéo.

### Phase 5 — Core Gameplay

- [ ] Movement, animation, camera, tilemap, collision, HUD, chuyển map.
- Nghiệm thu: người chơi điều khiển nhân vật trong làng/rừng, không đi xuyên vật cản, chuyển map đúng.

### Phase 6 — Combat

- [ ] Enemy AI, projectile, hitbox, HP, cooldown, loot, EXP, level up, respawn.
- Nghiệm thu: đánh được ít nhất 3 loại quái, phần thưởng lưu server và không cấp lặp.

### Phase 7 — Inventory & Equipment

- [ ] Item database, inventory 40 ô, potion, trang bị, cập nhật stats.
- Nghiệm thu: nhặt/dùng/trang bị/tháo item đúng, không nhân bản khi gửi yêu cầu lặp hoặc lỗi.

### Phase 8 — NPC, Quest & Shop

- [ ] Hội thoại, 5 nhiệm vụ, theo dõi objective, nhận thưởng, mua/bán.
- Nghiệm thu: hoàn thành một chuỗi nhiệm vụ từ nhận đến nhận thưởng; giao dịch thiếu tiền không thay đổi dữ liệu.

### Phase 9 — Save Game

- [ ] Auto save, load, reconnect, conflict handling, trạng thái mất kết nối.
- Nghiệm thu: thoát và vào lại khôi phục trạng thái; không ghi đè bằng version cũ.

### Phase 10 — Content Expansion

- [ ] Thêm class, map, quái, boss, skill tree, âm thanh và hiệu ứng.
- Nghiệm thu: mỗi nội dung mới hoạt động, không gây lỗi luồng MVP. Không bắt buộc toàn bộ nội dung mở rộng để đạt MVP.

### Phase 11 — Admin Dashboard

- [ ] Admin login, thống kê thực, user/item/quest management, logs.
- Nghiệm thu: admin thực hiện tác vụ hợp lệ; player thường nhận lỗi phân quyền; audit log được ghi.

### Phase 12 — Testing & Optimization

- [ ] Unit, integration, security, performance, fix bug, tối ưu FPS/memory/query.
- Nghiệm thu: luồng chính và các kiểm thử bảo mật trọng yếu pass; ghi rõ benchmark thực tế và lỗi còn tồn tại.

### Phase 13 — Web Deployment (mở rộng)

- [ ] Sau khi bản Windows ổn định, build Emscripten, transport web async, game loop trình duyệt, CORS/HTTPS, triển khai backend và web.
- Nghiệm thu: game tải được trên browser, đăng nhập và lưu tiến trình qua backend thật; không tuyên bố thành công nếu chưa kiểm tra.

### Phase 14 — Documentation

- [ ] GDD, SRS, BFD, Use Case tổng quát/chi tiết, Activity, Sequence, Class, Component, Deployment, ERD, Data Dictionary, API, Test Cases, hướng dẫn cài đặt/sử dụng.
- Nghiệm thu: tài liệu phản ánh đúng source code, schema và API hiện tại; người khác có thể cài đặt theo README.

## 26. Quy tắc làm việc bắt buộc cho Codex

1. Không xây dựng toàn bộ dự án trong một lần chỉnh sửa lớn; chia thành Phase/Task nhỏ.
2. Đọc repository trước khi sửa; không tự xóa chức năng đang chạy hoặc ghi đè thay đổi của người dùng.
3. Ưu tiên vòng gameplay MVP hoàn chỉnh trước nội dung mở rộng.
4. Không viết chức năng giả hoặc để TODO thay thế chức năng chính đã được tuyên bố hoàn thành.
5. Không hardcode đường dẫn tuyệt đối, credential hoặc API secret.
6. Mỗi chức năng có xử lý lỗi và tiêu chí nghiệm thu.
7. Build/test sau mỗi nhóm thay đổi, sửa lỗi trước Phase tiếp theo.
8. Không chạy git reset --hard, lệnh phá hủy dữ liệu, migration xóa dữ liệu thật hoặc cài công cụ hệ thống khi chưa được cho phép.
9. Không commit/push hoặc deploy public nếu chưa được yêu cầu.
10. Cập nhật PROGRESS.md sau mỗi Task: trạng thái, file đã sửa, command đã chạy, kết quả thực tế, blocker và task tiếp theo.
11. Không tuyên bố hoàn thành nếu chưa kiểm thử; phân biệt PASS, FAIL, NOT RUN và BLOCKED.
12. Nếu bị chặn, chẩn đoán nguyên nhân, thử phương án an toàn, ghi hướng dẫn chính xác cho người dùng.
13. Giữ code modular, dễ đọc, tránh overengineering; tài liệu hóa các quyết định ảnh hưởng kiến trúc.
14. Không truy cập hoặc tiết lộ bí mật của người dùng; dùng dữ liệu test riêng.

## 27. Tiêu chí hoàn thành MVP

- [ ] Game C++ build thành công và chạy được trên Windows.
- [ ] Backend khởi động, MySQL kết nối và migration chạy được.
- [ ] Đăng ký, đăng nhập, tạo/chọn nhân vật qua API thật.
- [ ] Nhân vật di chuyển, animation, camera, collision; tối thiểu 2 map và 1 class hoàn chỉnh.
- [ ] Tối thiểu 3 loại quái, combat, loot, EXP, level up.
- [ ] Inventory, equipment, shop mua/bán và tối thiểu 5 nhiệm vụ.
- [ ] Lưu/tải tiến trình từ database; xử lý mất mạng và xung đột.
- [ ] Admin dashboard với số liệu thực và kiểm tra phân quyền.
- [ ] Kiểm thử luồng chính, ownership, transaction, chống cấp thưởng lặp.
- [ ] README, ERD, API docs, test cases và hướng dẫn build/run đầy đủ.

## 30. Prompt tiếp tục cho các phiên Codex

> Đọc AGENTS.md, docs/PLAN.md và docs/PROGRESS.md. Kiểm tra git status, xác định Task tiếp theo chưa hoàn thành. Triển khai thay đổi nhỏ, build và kiểm thử thực tế, sửa lỗi, cập nhật tiến độ. Không làm hỏng chức năng hiện tại và không tự ý commit/push. Báo cáo file đã sửa, lệnh chạy, kết quả và blocker nếu có.
