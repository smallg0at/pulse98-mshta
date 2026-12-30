# Pulse 98 IExpress 自解压包

Win98 英文兼容版的可选 IExpress 自解压包，对应 Release 附件 `PULSE98E.EXE`（77,072 字节）。

## 文件

| 文件 | 说明 |
| --- | --- |
| `LAUNCH.VBS` | 包内启动脚本，逐字节取自最终构建 |
| `PULSE98E.SED` | Windows 2000 IExpress 向导保存的指令文件 |
| `README.TXT` | 解压后留在临时目录中的说明文字 |

`PULSE98E.SED` 里的路径来自构建机桌面（`C:\Documents and Settings\user\Desktop\`），换机器重打时改 `SourceFiles0`、`TargetName` 和 `DisplayLicense` 即可。载荷文件对应关系：

- `PULSE98.HTA` ← 仓库根目录 `Pulse98-Win98-English.hta`（rev 4）
- `MEMINFO.EXE` ← `win98-helper/MEMINFO.EXE`
- `README.TXT` ← 本目录 `README.TXT`
- `LAUNCH.VBS` ← 本目录 `LAUNCH.VBS`

## 为什么用 VBS

包内原本尝试过 `RUN.CMD`，但 WEXTRACT 直接调用 `CreateProcess` 执行 `AppLaunched` 指向的文件；`.CMD` 是批处理脚本，不是 Win32 可执行文件，运行时报：

```text
Error creating process <C:\WINDOWS\TEMP\IXP000.TMP\RUN.CMD>. Reason: %1 is not a valid Win32 application.
```

改成 `cmd.exe /c RUN.CMD` 需要重新走向导；最终采用更直接的方案：

```ini
AppLaunched=wscript.exe LAUNCH.VBS
```

`LAUNCH.VBS` 用 `Wscript.ScriptFullName` 找到自身所在的解压目录，再以绝对路径调用 `mshta.exe`：

```vbscript
Set fso=CreateObject("Scripting.FileSystemObject")
Set sh = CreateObject("Wscript.Shell")
dir = fso.GetParentFolderName(Wscript.ScriptFullName)
sh.Run "mshta.exe """ & dir & "\PULSE98.hTA""", 1, True
```

`wscript.exe` 是合法的 Win32 主机，`Run(..., 1, True)` 等待 HTA 窗口关闭后 VBS 才退出，避免 WEXTRACT 提前清理解压目录。

## 构建与兼容性

- 构建工具：**Windows 2000 自带的 IExpress**。产物 stub 为 `WEXTRACT.EXE 5.00.2920`（x86，PE machine `0x14c`，Subsystem 版本 4.0）。
- **不要用 Windows 11 的 IExpress**：它打出的包内嵌 x64 WEXTRACT stub，Win98 无法运行。
- IExpress 向导选项：`Extract files and run an installation command`、Install Program 填 `wscript.exe LAUNCH.VBS`、reboot `Never`、输出文件名 `PULSE98E.EXE`。
- 目标环境需有 Windows Script Host（`wscript.exe`）；Win98 实测环境可用。包内 HTA 与 `MEMINFO.EXE` 和 rev 4 软盘镜像逐字节一致。

## 产物哈希

| 文件 | 字节数 | SHA-256 |
| --- | ---: | --- |
| `PULSE98E.EXE`（Release 附件） | 77,072 | `23628ED3200A21504D00F0FF47CBC49DC1D59466FD772F80763C6F7DC4244E21` |
| `LAUNCH.VBS` | 202 | `5E112D76D95B4F68110BC3AE8EF2FD2E8D7962CA59B6B9D3B7FE3E7A96D69D77` |
| `PULSE98.HTA` | 35,707 | `E20533D5AE890BCC2516C53D19A9E61939C398DDFD7FDDE501A952D9A0B8919A` |
| `MEMINFO.EXE` | 4,608 | `9E2343774F58B9B94308017D40B00728E46D93B5C553A0C6A064A5386C2E423B` |
