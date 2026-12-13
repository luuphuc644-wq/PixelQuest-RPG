# Dữ liệu

backend/db.js chạy database/schema.sql trước database/seed.sql. CREATE TABLE IF NOT EXISTS và INSERT IGNORE cho phép khởi động lại và giữ giá do quản trị viên đặt. Nếu sửa cấu trúc bảng đã tồn tại cần migration ALTER riêng. Dữ liệu thử không dùng chung với game.

```mermaid
erDiagram
 heroes ||--o| profiles : selects
 heroes ||--o{ positions : simulates
 drops ||--o| loot_zones : locates
 items ||--o| offers : lists
 users ||--o{ sessions : authenticates
 users ||--o{ heroes : owns
 users ||--o{ history : acts
 users ||--o{ receipts : submits
 heroes ||--o{ bag : stores
 items ||--o{ bag : occupies
 heroes ||--o{ drops : finds
 items ||--o{ drops : defines
 heroes ||--o{ progress : tracks
 quests ||--o{ progress : defines
 heroes ||--o{ encounters : fights
```

| Bảng | Khóa và ý nghĩa |
|---|---|
| users | id, username và email duy nhất, passhash bcrypt, admin/locked, created và last_login |
| sessions | token là SHA-256 của refresh token, user_id, expires |
| heroes | id, owner, name duy nhất, lvl/xp, hp/mp, gold, power/points, zone/x/y, version, last_hit/last_skill theo ms, dead |
| items | id, name, price theo vàng, bonus theo kind |
| bag | hero + slot, item, qty 1–99. 0–39 trong túi, 40 vũ khí, 41 áo, 42 đầu, 43 chân, 44 giày, 45 tay phụ, 46 nhẫn, 47 dây chuyền |
| drops | id, hero, item và x/y trong khu vực |
| quests | id, name, target là chỉ số loại quái hoặc -1 cho mọi loại, goal, xp, gold |
| progress | hero + quest, kills, claimed. Chưa có dòng nghĩa là chưa nhận |
| encounters | hero + spawn_id, hp, revive là thời điểm hồi sinh theo mili giây Unix |
| history | id, actor, action, detail, created. Giao dịch và thao tác quản trị |
| receipts | actor + nonce, fingerprint SHA-256 của phương thức, đường dẫn và nội dung, result lưu JSON phản hồi |
| profiles | hero PK/FK, role_name, talents dạng bit theo thứ tự Focus, Guard, Fury, Flow, Mastery, victory khi thắng Dragon |
| loot_zones | drop_id PK/FK đến drops, zone của vật phẩm rơi. Nếu dòng cũ chưa có vùng, dùng vùng 1 |
| positions | hero + spawn_id, x và y DOUBLE, updated BIGINT theo mili giây. Lưu tọa độ quái do server tính |
| monsters | id, name, hp, damage, gold, xp, speed. Tên duy nhất. Danh mục chỉ số quái |
| regions | id, name, open_flag. Chặn cổng tiến, cho phép trở lại vùng trước |
| offers | item PK/FK, available cho phép bán trong cửa hàng |

**Quy ước dữ liệu.** Bảng SQL dùng INT cho định danh, số lượng, chỉ số và giá. Mốc thời gian combat là BIGINT để so sánh mili giây. Trường created và expires theo lịch SQL. Chi tiết kiểu, độ dài và ràng buộc trong [DDL](../database/schema.sql). Các liên kết từ zone và spawn_id sang JSON được thực thi tại tầng nghiệp vụ, không có FK SQL. Các bảng regions và monsters được khởi tạo theo chỉ số mảng cùng tên tương ứng trong world.json. Đây là bảng tra cứu độc lập. FK từ các bảng con nhân vật có ON DELETE CASCADE. Tài khoản và lịch sử không bị xóa khi người chơi xóa nhân vật.

**Vận hành.** DDL chạy trước seed. Bản cũ thiếu profiles tự nhận Archer. offers tự tạo cho món bán được. Giữ nguyên giá và danh mục đã chỉnh. Tập tin [workbench.sql](../database/workbench.sql) cung cấp sáu báo cáo. Tài khoản pq_report chỉ xem các bảng trò chơi và lịch sử, không xem users, sessions và receipts.

**Sao lưu và phục hồi cục bộ.** Thoát toàn bộ client và máy chủ, kiểm tra log Shutdown complete. Sao chép nguyên thư mục dữ liệu và hai tệp cấu hình cùng tên gốc sang nơi riêng tư, có kiểm soát truy cập. Không gửi các tệp này trong đồ án. Khi phục hồi dùng cùng phiên bản máy chủ, thử trên một bản sao tách biệt. Đối chiếu số nhân vật, trang bị, tiến độ, version và đăng nhập trước khi chuyển dữ liệu chính. Chưa kiểm chứng phục hồi từ bản sao.
