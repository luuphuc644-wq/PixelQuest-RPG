# API cục bộ

Đường dẫn gốc http://127.0.0.1:3781/api/v1/. Body JSON, phản hồi thành công có data. Lỗi nghiệp vụ có error.message và requestId. Header Authorization dùng Bearer access token. Các thao tác nhân vật yêu cầu quyền sở hữu.

| Phương thức và đường dẫn | Body hoặc dữ liệu trả về |
|---|---|
| GET health, ready | Tiến trình, khả năng truy vấn bảng heroes |
| POST auth/register | username, email, password, confirm |
| POST auth/login | identifier, password → access 15 phút, refresh 7 ngày, username, admin |
| POST auth/refresh | refresh dùng một lần, trả cặp token mới |
| GET auth/me | username, email, admin |
| POST auth/logout, auth/change-password | {} hoặc current và password mới |
| GET characters | Danh sách nhân vật của tài khoản |
| POST characters | name và class trong Archer (mặc định), Warrior, Mage, Assassin |
| DELETE characters/:id | confirm là tên nhân vật |
| GET characters/:id | h, stats, types, regions, items, bag, quests, progress, mobs, drops, damage, loot, now |
| POST characters/:id/action | op, version, x, y và đối số bên dưới. Trả cùng cấu trúc với GET |
| GET admin/dashboard | search và page, 20 người mỗi trang, tổng hợp, danh mục và lịch sử |
| PATCH admin/users/:id | value 0 hoặc 1 để mở hoặc khóa |
| PATCH admin/items/:id, admin/quests/:id | value là giá mua 2–10000 hoặc vàng thưởng 0–10000 |

Ví dụ khi đang gần Keeper và phiên bản hiện tại bằng 7

```json
{"op":"buy","id":1,"quantity":2,"version":7,"x":633,"y":470}
```

- save, tick, portal, power, heal, respawn, sort không cần đối số thêm.
- accept, claim dùng id nhiệm vụ. hit, skill, hurt dùng id điểm sinh quái. pickup dùng id vật phẩm dưới đất. buy dùng id danh mục.
- use, unequip, discard, sell dùng slot. move, split thêm to. quantity mặc định 1, tối đa 99 khi mua, bán, bỏ, tách.
- Gửi Idempotency-Key riêng cho từng ý định giao dịch. Gửi lại cùng body và key trả trạng thái gốc. Nội dung khác cùng key hoặc version cũ trả 409. Đọc lại GET nhân vật khi xung đột. 400 cho đầu vào sai, 401 cho phiên hết hạn, 403 thiếu quyền, 404 nhân vật không thuộc người chơi.

Các API gameplay dùng chung action để đồng bộ toàn bộ trạng thái sau giao dịch. Tài liệu này mô tả các route đang chạy.
Xem thêm [OpenAPI](openapi.json) cho cấu trúc request. Phản hồi được mô tả tóm tắt.

## Mở rộng

learn nhận id từ 0 đến 4 theo world.skills. Cần đủ điểm và các bit cha trong h.talents. h.role_name là nghề, h.victory ghi chiến thắng. stats trả attack, defense, speed, crit, range, cost và multiplier. tick đồng bộ tọa độ quái của vùng hiện tại, không gửi tọa độ quái từ client. Với hit/skill/hurt, id là chỉ số toàn cục trong world.spawns, không phải chỉ số trong mảng mobs đã lọc. Server xác định cổng gần nhất dựa trên x,y, bác bỏ đích không hợp lệ hoặc đang khóa.

GET admin/dashboard còn trả heroes theo tên, classes, activity theo ngày đăng ký, monsters, regions và offers. Bộ lọc search áp dụng độc lập cho tên tài khoản và tên nhân vật. Chỉ có ngày phát sinh đăng ký mới được thống kê. Không suy diễn số người online.

| Đường dẫn sau /admin/content/ | POST tạo | PATCH thêm /{id} |
|---|---|---|
| items | name, price, bonus, kind | name, price, bonus |
| quests | name, target, goal, xp, gold | name, goal, xp, gold |
| monsters | Không | name, hp, damage, speed, xp, gold |
| regions | Không | name, open_flag 0 hoặc 1, không đóng làng |
| offers | Tự tạo theo item | available 0 hoặc 1 |

PATCH gửi ít nhất một trường. Tên nội dung dùng ASCII dài 2–22 ký tự. Không đổi loại vật phẩm hay loại quái của nhiệm vụ đã tạo. Thay đổi được ghi vào history. Không có xóa cứng danh mục. Xem [định nghĩa JSON](openapi.json) và [bộ kiểm tra phía server](../backend/admin.js).
