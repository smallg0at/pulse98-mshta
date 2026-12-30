# Pulse 98 IExpress + Advanced INF 安装包

Win98 英文兼容版的 IExpress 自解压安装包来源。包解开后不再用 VBS 直接拉起 HTA，而是执行经典 Advanced INF 安装器：

```text
rundll32.exe advpack.dll,LaunchINFSection PULSE98.INF,DefaultInstall
```

## 文件

| 文件 | 说明 |
| --- | --- |
| `PULSE98.INF` | Win9x / Win2000 Advanced INF 安装脚本（纯 ASCII、CRLF） |
| `PULSE98E.SED` | Windows 2000 IExpress 向导保存的指令文件，已改为启动 INF |
| `README.TXT` | 解压到临时目录中的原始说明 |

`PULSE98E.SED` 里的路径来自构建机桌面（`C:\Documents and Settings\user\Desktop\`），换机器重打时改 `SourceFiles0`、`TargetName` 与 `DisplayLicense`。载荷文件对应关系：

- `PULSE98.HTA` ← 仓库根目录 `Pulse98-Win98-English.hta`（rev 4，打包前改名为 `PULSE98.HTA`）
- `MEMINFO.EXE` ← `win98-helper/MEMINFO.EXE`
- `PULSE98.INF` ← 本目录 `PULSE98.INF`
- `README.TXT` ← 本目录 `README.TXT`

## 安装器做了什么

- `CustomDestination=Pulse.Dest`：`49000` 指向 `HKLM\Software\Microsoft\Windows\CurrentVersion\ProgramFilesDir`，回退 `%24%\Progra~1`。
- `CopyFiles=Pulse.Files`：把 `PULSE98.HTA`、`MEMINFO.EXE` 和 `PULSE98.INF` 自己一起复制到 `%ProgramFiles%\Pulse98`，临时目录被清掉后卸载器仍能找到 INF。
- `AddReg=Pulse.AddReg`：写入 `HKLM\Software\Microsoft\Windows\CurrentVersion\Uninstall\Pulse98` 的 `DisplayName` 与 `UninstallString`。
- `UpdateInis=Pulse.AddLinks`：改写 `setup.ini` 的 `progman.groups`，在开始菜单 `Programs` 下建立 `Pulse 98` 程序组及运行、卸载两项（Win98 / Win2000 的老式程序组做法，不依赖 NT 专属的 `ProfileItems`）。
- `BeginPrompt` / `EndPrompt`：安装前询问是否装入 Program Files，完成后提示从开始菜单启动。
- `DefaultUninstall`：`DelFiles`、`DelReg`、`UpdateInis` 清掉文件、注册表与快捷方式，再由 `RunPostSetupCommands` 调用 `rundll32.exe advpack.dll,DelNodeRunDLL32` 删除空目录。

## 重新打包

1. 在 Windows 2000 虚拟机中把 `PULSE98.HTA`、`MEMINFO.EXE`、`README.TXT`、`PULSE98.INF` 放到 `C:\Documents and Settings\user\Desktop\`。
2. 运行 IExpress Wizard，选择 **Open an existing Self Extraction Directive file**，打开更新后的 `PULSE98E.SED`（或手工按上述设置填向导）。
3. 确认 Install Program 页为 `rundll32.exe advpack.dll,LaunchINFSection PULSE98.INF,DefaultInstall`，且文件列表包含 `PULSE98.INF`。
4. 生成新的 `C:\Documents and Settings\user\Desktop\PULSE98E.EXE`，再复制到软盘镜像。
5. 发布到现代 Windows 时把产物重命名为 **`P98SETUP.EXE`**：文件名中的 `SETUP` 会让 Windows 10/11 的安装程序检测弹出 UAC；旧 WEXTRACT 没有 UAC manifest，以不含 setup/install/update 的名字运行时无法写入 `Program Files` 和 `HKLM`。改名不改变二进制或 SHA-256。`PULSE98E.SED` 的 `TargetName` 保留原构建名，以维持与已发布制品的可复现对应。

**必须用 Windows 2000 或更早的 IExpress**：Windows 11 的 IExpress 内嵌 x64 WEXTRACT stub，无法在 Win98 上运行。

## 路径引号

- Win98 / Win2000 的 `Program Files` 带空格，最容易翻车的是 `UpdateInis` 生成的快捷方式：`setup.ini` 里裸路径会在空格处截断，报 `Windows is searching for Program`。
- `[Pulse.AddLinks]` 的 `Pulse 98` 快捷方式目标用 6 个开头引号、7 个结尾引号，落盘后 `grpconv` 才能得到带引号的完整路径；同组的卸载快捷方式把 INF 路径用四层引号包住。
- `[Pulse.AddReg]` 的 `UninstallString` 与 `[Pulse.Cleanup]` 的 `DelNodeRunDLL32` 路径也显式加引号，避免带空格路径被截断。
- 若仍想避开多层引号，英文版 Win98 SE / Win2000 可用 8.3 短名 `%24%\Progra~1\Pulse98\PULSE98.HTA`（无空格），但当前 INF 保留可移植的长路径写法。
