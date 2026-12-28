# YUERAN_Rendering-Program-for-CH32V203

发布很仓促，资料还在陆续完善中，先看用户手册吧））

单片机源码在 MCU 文件夹，上位机工具在 Python Tool 文件夹

## 开源协议 / License

- Project: YUERAN (悦冉)
- Repository: YUERAN_Rendering-Program-for-CH32V203
- Copyright (C) 2026 芩月 (CinYue)
- Studio: 指针砚工作室 (INKPTR Studio)
- License: GNU General Public License v3.0 or later (GPL-3.0-or-later)

本项目自有代码版权归原作者所有，按 GPLv3（或更高版本）发布。完整许可证见仓库根目录的 `LICENSE`。

任何人可以依据 GPLv3 修改和再分发本项目，但应当：

1. 保留本项目的版权声明、GPLv3 许可证文本及所有第三方许可声明；
2. 对修改过的文件添加显著说明，标明“已修改”及修改日期（GPLv3 第 5(a) 条也有此要求）；
3. 不得暗示修改版由原作者维护、认可或背书。

修改版中由他人新增或修改的部分，其版权归相应修改者所有；原作者不主张对他人修改部分的版权，也不对修改版承担维护、担保或责任。

本声明不改变 GPLv3 的许可条件，修改版仍须遵守 GPLv3。

### 第三方组件 / Third-party components

- **qrcodegen** — Copyright (c) Project Nayuki, MIT License.
  - Upstream: https://www.nayuki.io/page/qr-code-generator-library
  - 原 MIT 许可证声明保留在 `User/MODE/src/qrcodegen.c` 和
    `User/MODE/inc/qrcodegen.h` 文件头中。
  - 本项目对 qrcodegen 的修改：
    - 固定为 QR Version 3、ECC M、29×29；
    - 将 32 字节 `QRcode_DATA` 编码为 52 位 Base32 字符并写入
      QR Alphanumeric 模式；
    - 将二维码按 4 模块静区渲染到 `MidFRAME[8][128]`。
  - qrcodegen 原始部分继续按 MIT License 提供。
