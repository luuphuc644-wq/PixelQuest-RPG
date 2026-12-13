# Thiết kế game · The Amber Trail

## Trải nghiệm

Người chơi bảo vệ làng bằng cách nhận nhiệm vụ, săn quái, mang hổ phách về bán và đổi vàng lấy trang bị. Mục tiêu dài hạn là hạ Dragon ở đền. Sau chiến thắng có thể tiếp tục chơi và hoàn tất nhiệm vụ còn lại. Mỗi tài khoản có ba vị trí nhân vật, tiến trình độc lập.

| Lớp | Tầm đánh | Công thêm | Thủ | Tốc độ | Chí mạng | Kỹ năng |
|---|---:|---:|---:|---:|---:|---|
| Archer | 336 | 0 | 0 | 170 | 10% | Piercing shot |
| Warrior | 92 | 6 | 5 | 155 | 8% | Earth cleave |
| Mage | 368 | 3 | 0 | 160 | 12% | Star fire |
| Assassin | 114 | 1 | 1 | 215 | 30% | Shadow cut |

Lớp tầm gần có hiệu ứng chém. Archer và Mage dùng hiệu ứng đạn. Bốn kỹ năng đều dùng cơ chế nhân sát thương lên một mục tiêu. Client ưu tiên mục tiêu gần nhất có đường ngắm. Lớp không khóa loại vũ khí trong cửa hàng.

## Kinh tế và chiến đấu

- Nhân vật mới có 100 HP, 60 MP, 45 vàng, ba Red tonic và hai Moon dew. Mỗi cấp tăng 10 HP tối đa. Đạt 100 × cấp hiện tại EXP thì trừ ngưỡng, tăng cấp, hồi HP/MP và thêm hai điểm. EXP thừa được giữ.
- Công bằng 14 + 2 × cấp + Power + công lớp + vũ khí + nhẫn + dây chuyền + Focus. Đòn thường dùng công, kỹ năng nhân 3 hoặc 4. Chí mạng nhân đôi. Đòn quái gây ít nhất 1 sát thương sau phòng thủ. K cần 12 MP hoặc 7 khi có Flow. Hạ quái hồi 4 MP. Hồi sinh tại làng khi chết.
- Phím C tăng Power. Phím T dùng cùng quỹ điểm. Focus cộng 4 công, Guard cộng 3 thủ. Fury cộng 15 điểm phần trăm chí mạng. Mastery yêu cầu cả hai nhánh. Mở một nút tốn một điểm và chưa hỗ trợ hoàn lại.
- Chạy nhanh tiêu hao thể lực, lướt tốn 25. Vật phẩm chồng tối đa 99. Bán một món nhận phần nguyên của nửa giá. Túi đủ 40 ô vẫn gộp được nếu còn chỗ trong chồng. Mỗi lần hạ quái có thể để lại một hổ phách, tối đa 40 vật rơi đang chờ trên mỗi nhân vật.

```mermaid
flowchart LR
 P[Điểm khi lên cấp] --> Focus --> Fury --> Mastery
 P --> Guard --> Flow --> Mastery
 P --> Power
```

## Hành trình

| Khu vực | Đối thủ | Vai trò |
|---|---|---|
| Starter Village | An toàn | Nhận và trả nhiệm vụ, hồi phục, mua bán |
| Green Forest | Slime, Goblin, Wolf | Làm quen kỹ năng và tích lũy vàng |
| Ancient Cave | Wolf, Skeleton | Hành lang hẹp, rèn né đòn |
| Forgotten Dungeon | Skeleton, Orc | Cần phòng thủ và bình hồi phục |
| Dark Castle | Orc, Dark Knight | Chuẩn bị cho đền |
| Dragon Temple | Dark Knight, Dragon | Dragon dưới nửa máu tăng tốc, tầm phát hiện và sát thương |

Bản đồ 1600 × 960, khung nhìn 1280 × 720. Đi về đông để đi tiếp, phía tây để quay lại. Mỗi bản đồ có giới hạn và khối cản riêng. Tên vùng do quản trị viên chỉnh sửa. Đóng vùng chặn đi tiếp nhưng cho phép quay lại.

Năm nhiệm vụ mặc định nằm trong database/seed.sql. Protect the village yêu cầu 5 Slime, Goblin watch cần 3 Goblin, Howling woods cần 2 Wolf, Clear the trail và Amber patrol lần lượt cần 6 và 12 quái bất kỳ. Một lần hạ có thể tính cho nhiều nhiệm vụ đang nhận. Mỗi nhiệm vụ thêm hai bình máu khi trả.

## Hình ảnh và âm thanh

media.hpp dựng atlas RGBA từ mã vẽ pixel cho 4 lớp × 10 trạng thái × 4 khung, ô 72 × 72. Các trạng thái gồm đứng, đi, chạy, đánh, kỹ năng, lướt, trúng đòn, chết, tương tác và dùng vật phẩm. Hướng trái dùng lật ngang. Trạng thái chết ưu tiên cao, sau đó lướt và các hành động có thời lượng. Bản đồ tĩnh được vẽ vào texture khi chuyển vùng. Quái dùng sprite lập trình riêng. Giai điệu, hiệu ứng tổng hợp PCM mono 22.050 Hz và font mặc định Raylib. Esc cho bật tắt nhạc và điều chỉnh âm lượng. Chưa có bản thu hay họa sĩ bên ngoài.
