FF iOS - ESP + AIM (resolve theo ten, khong can offset tinh)
=============================================================

1. TRONG PACKAGE CO GI
   ff_il2cpp.h        - bind 256 ham il2cpp_* bang dlsym + helper doc class/method/field/List
   ff_game.h/.cpp     - resolve Player/GameFacade/Match/Camera theo TEN, chup snapshot ESP, aim step
                        + dump_namespace(): ghi toan bo field offset + method cua build nay ra file
   FFOverlay.mm       - overlay UIKit: box + ten + thanh mau + menu bat/tat + slider FOV/smooth
   Tweak.xm           - entry: doi il2cpp san sang -> bat worker -> gan overlay
   Makefile           - Theos
   ff_probe.js        - chay Frida de lay field offset + RVA tung ham cua build dang cai
   offset_ios_report.txt - bao cao: file may gui la gi, bang export il2cpp that, thu tu resolve


2. VI SAO KHONG PHAI "OFFSET CUNG"
   File UnityFramework.bin may gui la code may arm64, ten class/ham nam trong
   global-metadata.dat (file rieng trong IPA). Trong binary: COW.GamePlay / get_CurHP /
   SetAimRotation deu 0 hit => khong the boc so tinh nhu ban Android dump.cs truoc do.
   Nen package nay resolve class -> method -> field theo TEN luc game dang chay.
   Doi OB chi can ten ham con dung la chay; ten bi doi thi bam Dump hoac chay ff_probe.js
   roi sua danh sach candidate trong ff_game.cpp (tim_player_list_method, find_method_h...).


3. BUILD (Theos, may co jailbreak)
   - Cai Theos: bash -c "$(curl -fsSL https://raw.githubusercontent.com/theos/theos/master/bin/install-theos)"
   - Copy thu muc nay vao $THEOS/tweaks/ffesp (hoac bat ky dau), chay:
        make package FINALPACKAGE=1
   - Cai file .deb bang Sileo/Zebra, hoac:
        make package install
   - Target process mac dinh trong Makefile la "FreeFire"; neu bundle khac thi sua
     INSTALL_TARGET_PROCESSES cho dung ten process (kiem tra bang `frida-ps -U`).

   Khong co theos / khong jailbreak: dung cach inject dylib bang TrollStore/Esign
   (them dylib da build vao app roi ky lai). iOS khong cho chen process ngoai.


4. DUNG
   - Mo game -> doi ~5-8s -> goc phai tren co nut "Z".
   - Bam Z: bat/tat ESP, Box, Ten, Khoang cach, Aimbot, Bo qua dong doi, Chi hien khi thay.
   - Slider FOV: ban kinh aim (pixel). Slider smooth: 1.0 = giat ngay, 0.1 = rat muot.
   - Nut "Dump offset": ghi ff_dump.txt trong tmp cua app (xem NSLog [FF] dump -> path).
     File do chua toan bo class/field offset/method cua namespace COW.GamePlay => day chinh la
     bang offset tinh cho build nay, copy so vao code neu muon hardcode cho nhanh.


5. NEU KHONG LEN ESP
   a) Xem NSLog: "[FF] khong resolve duoc class" => ten class/ham doi -> chay ff_probe.js de xem
      ten that, hoac bam Dump xem danh sach.
   b) ESP len nhung box lech: do WorldToScreenPoint tra pixel, overlay chia theo scale man hinh.
      Neu may scale la 2.0/3.0 ma box lech, sua he so chia trong FFOverlay.mm (bien `s`).
   c) Aim khong an: mot so ban SetAimRotation nhan Vector3 (huong) chu khong phai Quaternion -
      code da check kieu tham so va tu chon; neu van khong an thi hook thang
      Player.SetAimRotation hoac ghi field m_CurrentAimRotation (da lam ca 2 duong).
   d) IsVisible/get_IsDead bi inline => hook that bai. Khi do hook ham goi no
      (TakeDamage / get_IsReallyDead) hoac patch instruction, giong ban Android truoc.


6. LAY SO THAT BANG FRIDA (khong can build tweak)
   frida -U -f <bundle_id> -l ff_probe.js
   Script in ra: field +0x..., method RVA=0x... (RVA = methodPointer - base UnityFramework)


7. CANH BAO
   - Chi dung tren may/tai khoan cua may. FF co AC server-side: aim giat qua nhanh, sua
     rotation lien tuc de bi flag; de smooth thap va dung FOV nho.
   - Moi ban update la offset/ten doi. Code nay resolve runtime nen do ben hon,
     nhung khong phai bat tu.
