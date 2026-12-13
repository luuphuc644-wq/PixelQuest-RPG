# Phân rã chức năng và ca sử dụng

## BFD

```mermaid
flowchart TD
 A[PixelQuest] --> B[Tài khoản] & C[Chơi game] & D[Kinh tế] & E[Quản trị] & F[Hạ tầng]
 B --> B1[Đăng ký, xác thực, đổi mật khẩu qua API]
 B --> B2[Chọn nhân vật và lớp]
 C --> C1[Di chuyển, tương tác, cổng]
 C --> C2[Đánh quái và boss]
 C --> C3[Tăng cấp và học kỹ năng]
 D --> D1[Túi và trang bị]
 D --> D2[Cửa hàng, nhiệm vụ, thưởng]
 E --> E1[Thống kê và phân quyền]
 E --> E2[Danh mục và lịch sử]
 F --> F1[SQL, lưu và khôi phục phiên]
 F --> F2[Client desktop và web]
```

## Tác nhân

```mermaid
flowchart LR
 G[Khách] --> L([Đăng ký hoặc đăng nhập])
 P[Người chơi] --> H([Quản lý nhân vật])
 P --> F([Khám phá và chiến đấu])
 P --> T([Trao đổi và nhận thưởng])
 P --> S([Lưu hoặc tiếp tục])
 A[Quản trị] --> M([Quản lý người chơi và nội dung])
 R[Người xem báo cáo] --> Q([Đọc các bảng game])
 H & F & T & S & M --> V([Xác minh phiên và quyền])
```

| Ca | Tiền điều kiện và luồng chính | Ngoại lệ và hậu điều kiện |
|---|---|---|
| UC01 Đăng ký | Khách nhập tên, email, hai lần mật khẩu. Máy chủ kiểm tra, băm và tạo dòng users | Trùng trả 409. Thành công quay về đăng nhập |
| UC02 Đăng nhập | Tên hoặc email và mật khẩu hợp lệ. Tạo phiên và đọc danh sách | Sai hoặc khóa trả 401. Đăng xuất thu hồi phiên |
| UC03 Tạo và xóa | Chủ tài khoản đặt tên và chọn lớp. Khởi tạo hero, profile và túi. Xóa yêu cầu nhập lại tên | Đủ ba nhân vật, tên trùng hoặc sai chủ thì từ chối |
| UC04 Chuyển vùng | Đứng gần cổng, nhấn E. Máy chủ kiểm tra rồi đặt tọa độ đích | Sai vị trí hoặc vùng đóng thì không đổi bản đồ |
| UC05 Chiến đấu | J/K chọn mục tiêu gần, kiểm tra đường đạn, trừ HP. Khi HP về 0 ghi hồi sinh và thưởng | Thiếu MP, tường chắn hoặc quái đã chết thì rollback. HP người chơi về 0 phải hồi sinh |
| UC06 Nhiệm vụ | Gặp Keeper, nhận, hạ đúng loại, về nhận thưởng | Thiếu mục tiêu hoặc đã trả thì giữ nguyên trạng thái |
| UC07 Cửa hàng | Chọn món, máy chủ tra giá, thay đổi túi và vàng, ghi lịch sử | Thiếu vàng hoặc túi đầy thì rollback cả giao dịch |
| UC08 Trang bị | Chọn món, đổi ô theo loại, tính lại chỉ số | Sai loại, thiếu ô khi tháo hoặc yêu cầu cũ bị từ chối |
| UC09 Lưu | Gửi vị trí và version khi còn phiên. Server xác nhận rồi tăng version | 409 tải lại trạng thái. Mất mạng hiển thị Reconnect |
| UC10 Quản trị | Đăng nhập admin, chọn danh mục, chỉnh ô, xác nhận. Kiểm tra miền giá trị, cập nhật và ghi history | Player nhận 403. Khóa người dùng thu hồi mọi phiên |
| UC11 Báo cáo | MySQL đang chạy. pq_report chạy các truy vấn tổng hợp trong workbench.sql | Không có quyền truy cập bí mật đăng nhập hoặc ghi bảng |
