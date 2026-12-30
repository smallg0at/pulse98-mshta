# 更新记录

记录 Pulse 98（`Pulse.hta` 与 `Pulse98-Win98-English.hta`）的功能演进、Windows 98 实机验证结果及制品 SHA-256 哈希。较早阶段未在仓库中注明精确日期的变更按主题归类，不补造日期。

---

## 2026-12-30

### IExpress + Advanced INF 安装包 `P98SETUP.EXE`（Windows 2000 构建）

#### 构建与启动

- 使用 Windows 2000 自带的 IExpress 打包；产物 stub 为 x86 `WEXTRACT.EXE 5.00.2920.0000`（PE machine `0x14c`、Subsystem version 4.0），不是 Windows 11 的 x64 stub。
- 包内载荷：`MEMINFO.EXE`、`PULSE98.HTA`（由 `Pulse98-Win98-English.hta` 改名）、`README.TXT` 与 rev 4 逐字节一致；另含 `PULSE98.INF`（纯 ASCII、CRLF）。最终包不再包含 `LAUNCH.VBS`。
- `PULSE98E.SED` 的启动项为 `AppLaunched=rundll32.exe advpack.dll,LaunchINFSection PULSE98.INF,DefaultInstall`，`FILE0..FILE3` 为 `MEMINFO.EXE`、`PULSE98.HTA`、`README.TXT`、`PULSE98.INF`。
- 更早的两条启动路线保留为历史：直接让 WEXTRACT 启动 `RUN.CMD` 会报 `%1 is not a valid Win32 application`（WEXTRACT 直接调用 `CreateProcess`，批处理不是 Win32 可执行文件）；随后曾用 `AppLaunched=wscript.exe LAUNCH.VBS` 成功启动过，对应中间构建（SHA-256 `23628ED3200A21504D00F0FF47CBC49DC1D59466FD772F80763C6F7DC4244E21`），现已由 INF 安装路线取代。

#### INF 安装与卸载

- `CustomDestination=Pulse.Dest` 将 `49000` 指向 `HKLM\Software\Microsoft\Windows\CurrentVersion\ProgramFilesDir`（回退 `%24%\Progra~1`）。
- `CopyFiles=Pulse.Files` 把 `PULSE98.HTA`、`MEMINFO.EXE` 与 `PULSE98.INF` 自身一起复制到 `%ProgramFiles%\Pulse98`，避免 IExpress 删除临时目录后卸载器丢失 INF。
- `AddReg=Pulse.AddReg` 写入 `HKLM\Software\Microsoft\Windows\CurrentVersion\Uninstall\Pulse98` 的 `DisplayName` 与 `UninstallString`。
- `UpdateInis=Pulse.AddLinks` 改写 `setup.ini` 的 `progman.groups`，在 `Programs → Pulse 98` 程序组下建立程序与卸载两个快捷方式；不使用 NT 专属的 `ProfileItems`。
- **路径空格修复**：第一次安装后点击快捷方式会弹 `Windows is searching for Program.`——`%49000%` 展开为 `C:\Program Files`，`setup.ini` 里的裸路径在空格处被截断。修复后程序快捷方式目标使用 6 个开头、7 个结尾的引号；卸载快捷方式中的 INF 路径、`UninstallString` 与 `[Pulse.Cleanup]` 的 `DelNodeRunDLL32` 路径也显式加引号。
- `DefaultUninstall` 通过 `DelFiles`、`DelReg`、`UpdateInis` 清理文件、注册表与快捷方式，再由 `RunPostSetupCommands` 调用 `rundll32.exe advpack.dll,DelNodeRunDLL32` 删除目录。

#### 实机验证（copy.sh/v86）

- 环境：`Microsoft Windows 98 4.10.2222`、`MSIE 5.0 / MSHTML`。修复引号后安装成功，开始菜单 `Programs → Pulse 98` 快捷方式可打开 `Pulse 98 - Win98 English Edition`。
- 实测截图：`Pulse 98 Setup` 的 “Install Pulse 98 to Program Files?” 提示框；运行中的 Pulse 98 蓝条显示 `RAM: 27% used` / `49.1 MB / 127.5 MB`，`Overview` 显示 `Physical RAM 49.1 MB used, 78.4 MB free, 127.5 MB total`、`Memory load 27%`，`mshta process` 仍为预期的 `N/A - PSAPI working-set API is not available (expected on stock Win98 SE)`。其余功能仍以 rev 4 的验证记录为准。
- 复现文件：`packaging/iexpress/PULSE98.INF`、`PULSE98E.SED`、`README.TXT`、`README.md`。

#### 现代 Windows 安装（Windows 11 实测）

- 旧 IExpress stub 没有现代 UAC manifest。以原名 `PULSE98E.EXE` 双击时没有触发提权：可看到 `Pulse98` 许可页与 `Pulse 98 Setup` 确认框，但同意后 rundll32 以普通用户权限写入 `Program Files` / `HKLM` 被拒，进程静默退出，文件、卸载键与快捷方式均未创建。
- Windows 安装程序检测只对文件名含 `setup` / `install` / `update` 等字样的旧程序自动请求 UAC。**只把文件重命名为 `P98SETUP.EXE`（二进制与 SHA-256 不变）**，双击即弹 UAC；同意后在同一台 Windows 11 上安装成功：
  - 文件：`C:\Program Files (x86)\Pulse98\` 下 `MEMINFO.EXE`、`PULSE98.HTA`、`PULSE98.INF`（x86 包的 32 位 Program Files 重定向，哈希与来源一致）。
  - 注册表：`HKLM\Software\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\Pulse98` 的 `DisplayName=Pulse 98`、`UninstallString=rundll32.exe advpack.dll,LaunchINFSection "C:\Program Files (x86)\Pulse98\PULSE98.INF",DefaultUninstall`。
  - 开始菜单：当前用户 `Start Menu\Programs\Pulse 98\Pulse_98.lnk`（目标 `C:\Program Files (x86)\Pulse98\PULSE98.HTA`）与 `Uninstall_Pulse_98.lnk`（目标 `rundll32.exe`，参数含带引号的 INF 路径）。
- 旧名 `PULSE98E.EXE` 在 Release 中已被 `P98SETUP.EXE` 替换；`packaging/iexpress/PULSE98E.SED` 的 `TargetName` 保留为原构建名以维持可复现哈希，发布前把产物重命名为 `P98SETUP.EXE`。

#### 制品 SHA-256

| 文件 | 字节数 | SHA-256 |
| --- | ---: | --- |
| `dist/P98SETUP.EXE`（Release 附件，gitignored） | 77,584 | `FC370E005EF0BCFD62767A7A0284809EDED7099CDF5D3C318A9B8B164998F47C` |
| `packaging/iexpress/PULSE98.INF` | 2,185 | `EC622A029D014560314AAB3B489547A352CA97C23E1BD0A3EC57EC9D221D3B13` |
| `packaging/iexpress/PULSE98E.SED`（Win2000 向导最终保存） | 1,049 | `DC16FFF561B93E174DEF21505BDAFF8BC37107098865C0E94546EEA05AB9A238` |
| `packaging/iexpress/README.TXT` | 2,581 | `2EEDFE711DEAD17579E69D12C10BBF460D13BF39BADF0FBA967261039F81CB1A` |

### 文档重组

- 重写 `README.md`，梳理结构并将现代主应用 `Pulse.hta` 与 Win98 兼容版 `Pulse98-Win98-English.hta` 分开说明。
- 将各修订的实测记录、COM 探测明细与镜像/文件哈希迁入本文件。
- 修正旧说明中的错别字（如“专用工具集”→“专用工作集”）。

### `Pulse98-Win98-English.hta` — 修订 4（当前）

#### 变更

- 新增 4.6 KB（4,608 字节）原生 Win32 x86 内存探针 `win98-helper/MEMINFO.EXE`（源码 `win98-helper/meminfo.c`）：无 C 运行时，仅导入 `kernel32.dll`；链接后将 PE 可选头中的 OS/Image/Subsystem 版本改为 `4.0` 并将 `DllCharacteristics` 置 `0`，以兼容 Win9x 加载器。
- 蓝色标题栏右上角实时显示 `RAM: xx% used` 与 `used / total`；`Overview` 顶部新增实时内存区域（物理内存、内存负载、页面文件/交换区，以及可用时的 `mshta.exe` 进程工作集）。
- 每 2 秒通过 `MEMINFO.EXE` 自动刷新，不依赖 TaskInfo、安装器或 WMI。
- 探针查找顺序：优先检查 HTA 同级目录的 `MEMINFO.EXE`，不存在时回退至 `win98-helper\MEMINFO.EXE`。
- 探针优先调用 `GlobalMemoryStatusEx`，在 Win98 上回退至 `GlobalMemoryStatus`；进程工作集通过动态加载 `psapi.dll` 调用 `GetProcessMemoryInfo`，缺失时进程行显示 `N/A`，系统 RAM 读数不受影响。

#### 实机验证（copy.sh/v86）

- 环境：`Microsoft Windows 98 4.10.2222`、`MSIE 5.0 / MSHTML`、640×480。
- 启动后蓝条显示 `RAM: 29% used` / `56.2 MB / 127.5 MB`，`Overview` 实时内存框正常显示且无横向滚动条。
- `GlobalMemoryStatus` 实测读数：
  - 物理内存：总计 `127.5 MB`，已用 `56.2 MB`，可用 `71.3 MB`，负载 `29%`。
  - 页面文件 / 交换区：总计 `62.2 MB`，已用 `24.5 MB`，可用 `37.8 MB`。
- 进程内存行：`N/A - PSAPI working-set API is not available (expected on stock Win98 SE)`。
- 后续滚动至 `This machine` 的验证截图（`assets/win98-test.png`）中，蓝条读数已实时更新为 `RAM: 30% used` / `56.5 MB / 127.5 MB`。

#### 制品 SHA-256

| 文件 | 字节数 | SHA-256 |
| --- | ---: | --- |
| `Pulse98-Win98-English.hta`（rev 4） | 35,707 | `E20533D5AE890BCC2516C53D19A9E61939C398DDFD7FDDE501A952D9A0B8919A` |
| `win98-helper/MEMINFO.EXE` | 4,608 | `9E2343774F58B9B94308017D40B00728E46D93B5C553A0C6A064A5386C2E423B` |
| `dist/Pulse98-Win98-English.img`（rev 4，gitignored） | 1,474,560 | `C7A3910E566D0958C0DFEE535B1338EB1C99BBA75649808D2A7B453DE8453EFF` |

### `Pulse98-Win98-English.hta` — 修订 3

#### 实机验证（copy.sh/v86）

- 环境：`Microsoft Windows 98 4.10.2222`、`MSIE 5.0 / MSHTML`、640×480。
- `PULSE98.HTA` 可直接从 1.44 MB FAT12 测试软盘启动，界面完整适配 640×480 无横向滚动条；状态栏 `Engine: MSIE 5.0 / MSHTML` 保持单行显示。
- 当 `%COMPUTERNAME%` 与 `%USERNAME%` 未展开时，`WScript.Network` / 注册表回退可正确显示主机名与用户名。
- `New Window` 在缺少 `decodeURI()` 的 IE 5.0 / JScript 5.0 下使用 `unescape()` 解码 `%20`，在含空格路径 `C:\WINDOWS\Desktop\Pulse Test\PULSE98.HTA` 中成功拉起独立 `mshta.exe` 实例。

#### COM 探测结果（干净 Win98 SE 虚拟机，4 / 7 可用）

| ProgID | 结果 |
| --- | --- |
| `WScript.Shell` | OK |
| `Scripting.FileSystemObject` | OK |
| `Shell.Application` | OK |
| `Microsoft.XMLHTTP` | OK |
| `ADODB.Stream` | N/A |
| `MSXML2.XMLHTTP` | N/A |
| `WbemScripting.SWbemLocator` | N/A |

说明：尽管缺少 `MSXML2.XMLHTTP`，旧版 `Microsoft.XMLHTTP` 仍可成功创建。

#### 制品 SHA-256

- `Pulse98-Win98-English.img`（rev 3 测试镜像，已被本地 rev 4 镜像覆盖）：`16143B23560569D3BC713E67E305669153BF6BD727A0B39D5AD11F513AA450B0`

---

## 早期演进（具体日期未在仓库内记录）

### `Pulse98-Win98-English.hta` 修订 1

- 从主应用拆出面向 Win98 SE / IE 5.0 的最小兼容版：纯 ASCII、无 BOM、CRLF 行尾，移除 `HTA:APPLICATION`、`X-UA-Compatible`、SVG、CSS3 渐变/变换与全部 WMI 查询。
- 改用 HTML 4 表格、原生控件和 ES3 JScript；保留 `Overview`、`Disk Drives`、`COM Probes`、`History` 四个页签，COM 探测当时为 6 项（尚未包含 `Microsoft.XMLHTTP`）。

### `Pulse98-Win98-English.hta` 修订 2

- 改为跟随屏幕可用工作区确定窗口尺寸，适配 640×480 且不出现外层滚动条；滚动限制在各页签内部。
- 环境变量 `%COMPUTERNAME%` / `%USERNAME%` 未展开时，回退到 `WScript.Network` 与注册表读取主机名和用户名。
- 精简工具栏为 `Refresh`、`New Window`、`Notepad`、`Clipboard`，关闭窗口改由标题栏 X 完成；名称含非 ASCII 字符的磁盘卷标回退显示 `Local disk`。
- 此阶段各修订没有单独归档镜像哈希；完整哈希记录从经过实机验证的修订 3 开始。

### `Pulse.hta` 主线能力与许可

- 实现单文件 Win98 经典外观主应用：灰银立体边框、海军蓝渐变标题栏、分段进度条，并固定 `X-UA-Compatible: IE=edge` 以在 Win10/11 上按 IE 11 / Trident 模式运行。
- 加入 HiDPI 矢量缩放（通过 `screen.deviceXDPI` / `deviceYDPI` 而非始终为 `1` 的 `devicePixelRatio`），按 `1120 × 820` 逻辑像素乘以倍率调整初始窗口并居中。
- 加入多窗口启动（独立 `mshta.exe` 实例）、记事本启动、本机磁盘（FSO）、设备列表（`Win32_PnPEntity` 搜索/筛选/详情）。
- 加入「系统神力」页：WMI 系统档案、注册表版本读取、内存最高 11 个进程快照、剪贴板写入并回读验证、文件夹当前层只读统计。
- 加入「宿主能力」页（6 项 ActiveX 现场探测）与「MSHTA 历史」时间线。
- 加入「本页内存占用」：按命令行与启动时间定位当前 `mshta.exe` PID，每 4 秒刷新专用工作集（`WorkingSetPrivate`）与总工作集（`WorkingSet`），多窗口各自独立采样。
- 项目采用 **MITNC-1.1** 许可（MIT + No Capture License 1.1，`LicenseRef-MITNC-1.1`），保留 TDM 权利。

#### 当前 `Pulse.hta` 参考哈希

| 文件 | 字节数 | SHA-256 |
| --- | ---: | --- |
| `Pulse.hta` | 108,496 | `D679D054147C355D62F3944B1FA30FD96FEF034A6898774F3D32EA3E861251EE` |
