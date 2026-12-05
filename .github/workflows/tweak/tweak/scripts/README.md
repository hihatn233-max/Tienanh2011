# Free Fire iOS — ESP + AIM (build bằng GitHub Actions)

Repo này build tweak iOS bằng **Theos trên GitHub Actions (macOS runner)**,
inject vào IPA Free Fire, và xuất ra **IPA cài được** — không cần máy Mac.

## 1. Chuẩn bị

- **IPA Free Fire đã decrypt** (FairPlay đã gỡ). IPA tải từ App Store bị mã hoá
  sẽ *không* inject được. Lấy từ nguồn decrypt bạn tin (appdb, decrypted.store,
  hoặc tự decrypt bằng `frida-ios-dump` / `bagbak` trên máy jailbreak).
- (Tuỳ chọn) **Chứng chỉ ký**: file `.p12` + mật khẩu + file `.mobileprovision`
  nếu muốn xuất IPA đã ký sẵn. Không có thì dùng bản unsigned + TrollStore
  / AltStore / ESign / Sideloadly để ký sau.

## 2. Cấu trúc
