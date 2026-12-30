# Pulse 98

**用 Windows 98 的外壳，重新打开一个 1999 年发布、今天还在 `System32` 里的组件。**

[![License: MITNC-1.1](https://img.shields.io/badge/License-MITNC--1.1-red.svg)](https://github.com/the-shop/mitnc/blob/v1.1/LICENSE)

Pulse 98 是单文件 HTML Application（`.hta`）：灰银立体边框、海军蓝渐变标题栏、分段进度条，底下接的都是真实的 Windows 本机接口——WMI 设备与进程、注册表、磁盘、剪贴板、文件夹统计和 ActiveX 探测。

没有 Electron、Node、构建步骤、`node_modules` 或远程资源。主应用就一个 `Pulse.hta`；至于“网页应用”该有的体面，它的总工作集倒也轻松“高达”百 MB 左右（口径见下文）。

![Pulse 98 英文兼容版在 Windows 98 SE / IE 5.0 虚拟机中的实测截图](assets/win98-test.png)

*Windows 98 SE / IE 5.0（copy.sh/v86，640×480）：英文兼容版实测*

> **安全提示**：HTA 以完全信任的本地应用运行，拥有当前用户的全部权限，没有沙盒。只打开你信任的 `.hta` 文件。

## 快速开始

仓库包含两份独立应用，面向不同年代的 Windows，都无需安装、管理员权限或联网：

- **`Pulse.hta`**：现代主应用，支持 Windows 7 SP1 及以上，需已安装 IE 11（Win10/11 下按 IE 11 / Trident 渲染）。
- **`Pulse98-Win98-English.hta`**：面向 Windows 98 SE / IE 5.0 的英文兼容测试版，纯 ASCII、ES3 JScript。

Win98 英文兼容版另提供可选的 **IExpress + Advanced INF 自解压安装包 `P98SETUP.EXE`**，作为 [win98-rev4 Release](https://github.com/smallg0at/pulse98-mshta/releases/tag/win98-rev4) 的第二个附件发布：Windows 2000 IExpress 解压后执行 `rundll32.exe advpack.dll,LaunchINFSection PULSE98.INF,DefaultInstall`，把程序装到 32 位 `Program Files\Pulse98`（64 位 Windows 上为 `Program Files (x86)\Pulse98`），并建立 `Programs → Pulse 98` 开始菜单组与卸载项。

在现代 Windows 上双击 `Pulse.hta`，或命令行启动：

```powershell
mshta.exe .\Pulse.hta
```

工具栏和菜单里的「新窗口」会再启动一个独立 `mshta.exe` 进程（各自独立统计内存）；「打开记事本」启动 `notepad.exe`；关闭窗口或「退出」仅结束当前实例。

## 主应用：`Pulse.hta`

| 页面 / 功能 | 内容 | 本机接口 |
| --- | --- | --- |
| 总览 | 主机名、用户、分辨率、IE 文档模式、本页内存占用、系统特性 | `WScript.Shell`、`screen`、WMI 性能计数器 |
| 本机磁盘 | 就绪固定磁盘的卷标、文件系统、容量与分段进度条 | `Scripting.FileSystemObject` |
| 设备列表 | 枚举 PnP 设备，按名称/类别/厂商/DeviceID 搜索筛选及详情 | WMI `Win32_PnPEntity` |
| 系统神力 | 系统档案、注册表版本、CPU、内存、启动时间、内存 Top 11 进程、剪贴板写入回读、文件夹当前层统计 | WMI、`RegRead`、`window.clipboardData`、`Shell.Application`、FSO |
| 宿主能力 | 现场探测 6 个 ActiveX 组件能否创建 | `ActiveXObject` |
| MSHTA 历史 | 1999 至今的时间线与本机 `mshta.exe` 版本 | 本地读取 + 内置文案 |
| 新窗口 / 记事本 | 启动独立 `mshta.exe` 或 `notepad.exe` | `WScript.Shell.Run` |
| HiDPI 适配 | 读取系统真实 DPI 矢量缩放并居中窗口 | `screen.deviceXDPI`、`transform: scale` |

6 个 ActiveX 探测项：`WScript.Shell`、`Scripting.FileSystemObject`、`Shell.Application`、`ADODB.Stream`、`MSXML2.XMLHTTP`、`WbemScripting.SWbemLocator`。

### 内存占用口径

总览页和状态栏每 4 秒刷新当前 `mshta.exe` 进程的内存（也可手动刷新），多开窗口时按命令行文件名和启动时间分别定位各自 PID：

- **主数值（专用工作集）**：`Win32_PerfFormattedData_PerfProc_Process.WorkingSetPrivate`，对齐任务管理器“内存”列；计数器不可用时退回 `Win32_Process.WorkingSetSize` 并改标“工作集”。
- **副数值（工作集总计）**：`WorkingSet`，包含 Trident / MSHTML 等共享 DLL 的常驻页，因此明显更大。

Windows 11（200% 缩放）实测：启动约 **23 MB 专用 / 82 MB 总计**；打开设备列表（400 个 PnP 行）后专用约 **33 MB**；切换多个页面后约 **45 MB 专用 / 107 MB 总计**。因 WMI 性能计数器存在数秒采样延迟，刚切页时与任务管理器略有出入属正常现象。

## Win98 英文兼容版

`Pulse98-Win98-English.hta`（当前修订 4）是为 Windows 98 SE / IE 5.0 裁剪的最小测试版，不与主应用功能对等：

- **约束**：纯 ASCII、无 BOM、CRLF 行尾；去掉 `HTA:APPLICATION`、`X-UA-Compatible`、SVG、CSS3 渐变/变换和全部 WMI 查询，使用 HTML 4 表格、原生控件与 ES3 JScript。
- **适配与回退**：按工作区尺寸适配 640×480 且无横向滚动条；`%COMPUTERNAME%`/`%USERNAME%` 未展开时回退 `WScript.Network` 或注册表；`New Window` 在无 `decodeURI()` 的 IE 5.0 上用 `unescape()` 解码 `%20` 路径。
- **标签页**：`Overview`、`Disk Drives`、`COM Probes`、`History`。
- **COM 探测**：7 项 `try/catch` 创建测试（比主应用多旧版 `Microsoft.XMLHTTP`）。干净 Win98 SE 实测 **4/7 OK**：`WScript.Shell`、`Scripting.FileSystemObject`、`Shell.Application`、`Microsoft.XMLHTTP` 可用；`ADODB.Stream`、`MSXML2.XMLHTTP`、`WbemScripting.SWbemLocator` 为 `N/A`。

**原生内存探针 `MEMINFO.EXE`**：兼容版每 2 秒调用 `win98-helper/MEMINFO.EXE` 刷新蓝条和 `Overview` 内存区。源码 `win98-helper/meminfo.c` 为纯 Win32 x86、无 CRT、仅导入 `kernel32.dll`，体积 4.6 KB（PE 版本头改为 4.0、`DllCharacteristics` 置 0 以兼容 Win9x 加载器）。系统内存优先走 `GlobalMemoryStatusEx`，Win98 上回退 `GlobalMemoryStatus`；进程工作集依赖 `psapi.dll`，原版 Win98 SE 缺失时进程行显示 `N/A`，系统 RAM 仍实时更新。HTA 启动后先查同级目录的 `MEMINFO.EXE`，再查 `win98-helper\`。

copy.sh/v86（Win98 SE `4.10.2222` / `MSIE 5.0`、640×480）已验证启动、无横向滚动、含空格路径新窗口、4/7 COM 探测和实时内存刷新；详细日志、数值与 SHA-256 见 [`CHANGELOG.md`](CHANGELOG.md)。

**可选 IExpress + Advanced INF 安装包 `P98SETUP.EXE`**：用 Windows 2000 自带 IExpress 生成，stub 为 x86 `WEXTRACT.EXE 5.00.2920`；包内 `PULSE98.HTA`、`MEMINFO.EXE`、`README.TXT` 与 rev 4 逐字节一致，另含 `PULSE98.INF`。`AppLaunched=rundll32.exe advpack.dll,LaunchINFSection PULSE98.INF,DefaultInstall`：确认后把 `PULSE98.HTA`、`MEMINFO.EXE` 和 `PULSE98.INF` 自身复制到 `%ProgramFiles%\Pulse98`，写入 `HKLM\...\Uninstall\Pulse98` 的 `DisplayName` / `UninstallString`，并通过 `UpdateInis` 改写 `setup.ini` 的 `progman.groups` 建立 `Programs → Pulse 98` 程序组。`DefaultUninstall` 清文件、注册表、快捷方式，再用 `DelNodeRunDLL32` 删除目录。Program Files 的空格会吃掉快捷方式命令里的裸路径，因此目标路径使用 6 个开头 / 7 个结尾引号，`UninstallString` 与 `DelNodeRunDLL32` 路径也显式加引号。Win98 SE / IE 5.0 实测安装成功，开始菜单快捷方式可启动应用（截图 `RAM: 27% used` / `49.1 MB / 127.5 MB`）。Windows 11 的 IExpress 内嵌 x64 stub，不能在 Win98 上运行；复现步骤、SED、INF 与重建说明见 [`packaging/iexpress/`](packaging/iexpress/README.md)。

**现代 Windows 与文件名里的 `SETUP`**：最终包内嵌的仍是 Windows 2000 的 `WEXTRACT.EXE`，没有现代 UAC manifest。Windows 的安装程序检测只会对文件名带 `setup` / `install` / `update` 等字样的旧程序自动请求提权，因此发布附件命名为 **`P98SETUP.EXE`**（实际二进制与旧名 `PULSE98E.EXE` 完全相同，SHA-256 不变）；双击会弹 UAC，提权后可正常安装到 `C:\Program Files (x86)\Pulse98`，卸载项写入 `HKLM\Software\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\Pulse98`，开始菜单快捷方式位于当前用户的 `Programs\Pulse 98`。旧文件名 `PULSE98E.EXE` 不含安装关键字，会以普通权限运行并在写 Program Files / HKLM 时静默失败；把它重命名为 `P98SETUP.EXE` 或右键“以管理员身份运行”即可。

## 实现细节

- **为什么是 IE 11**：`Pulse.hta` 通过 `<meta http-equiv="X-UA-Compatible" content="IE=edge">` 在 Win10/11 上启用 IE 11 文档模式（不加就会退回 IE 7 兼容模式，没人想这么干）。代码刻意停留在 ES5 / JScript 与 IE 11 CSS，契合“1999 年宿主跑在今天”的定位。
- **HiDPI 缩放**：`mshta.exe` 中 `window.devicePixelRatio` 始终为 `1`，而 `screen.deviceXDPI` / `deviceYDPI` 返回真实 DPI（200% 时为 `192`）。应用以 `max(deviceXDPI, deviceYDPI) / 96` 缩放 `#screen`，并按 `1120 × 820` 逻辑像素乘以倍率初始化居中窗口。

## 数据与安全

- **读取**：主机名、用户名、屏幕与 DPI、系统版本、CPU、内存、磁盘、PnP 设备与 DeviceID、进程名/PID/路径、注册表版本字段。
- **写入/外部动作**：仅在点击按钮或菜单时触发——写入本应用生成的系统摘要到剪贴板并回读校验（不读取展示原有剪贴板）；只读统计所选文件夹当前层的文件数、子文件夹数和总大小；启动 `notepad.exe` 或新的 `mshta.exe`。兼容版额外每 2 秒自动调用本地只读探针 `MEMINFO.EXE`。
- **零联网**：无远程资源、字体、脚本或统计。探测 `MSXML2.XMLHTTP` / `Microsoft.XMLHTTP` 仅测试对象创建。

## 目录结构

```text
mshta-pulse/
├── Pulse.hta                    # 主应用（现代 Windows / IE 11）
├── Pulse98-Win98-English.hta    # Win98 SE / IE 5.0 英文兼容版（纯 ASCII）
├── win98-helper/
│   ├── meminfo.c                # MEMINFO.EXE 源码（Win32 x86，无 CRT）
│   └── MEMINFO.EXE              # 4.6 KB 原生内存探针
├── assets/
│   └── win98-test.png           # Win98 SE / IE 5.0 实测截图（v86 虚拟机）
├── packaging/
│   └── iexpress/
│       ├── PULSE98.INF          # Advanced INF 安装/卸载脚本（纯 ASCII / CRLF）
│       ├── PULSE98E.SED         # Windows 2000 IExpress 向导指令文件
│       ├── README.TXT           # 解压后保留的原始说明
│       └── README.md            # 安装器行为、构建步骤与路径引号说明
├── README.md                    # 说明文档
├── CHANGELOG.md                 # 更新记录、Win98 实测日志与哈希
├── LICENSE                      # MITNC-1.1 许可全文
└── .gitignore                   # 忽略本地临时文件与 dist/
```

`dist/` 为 gitignored 的本地输出目录，存放待发布的 1.44 MB FAT12 测试软盘镜像（如 `dist/Pulse98-Win98-English.img`）和 IExpress 自解压包 `dist/P98SETUP.EXE`；实际下载见 [win98-rev4 Release](https://github.com/smallg0at/pulse98-mshta/releases/tag/win98-rev4)。仓库仅附带上述一次性 v86 虚拟机的 Win98 截图；`Pulse.hta` 默认界面会直接暴露真实主机名、用户名、DeviceID 和进程路径，因此不附带主应用截图。

## 限制

- 仅限 Windows，依赖 `mshta.exe`、MSHTML / Trident、ActiveX 与（主应用所需的）WMI。
- 固定 IE 11（兼容版 IE 5.0 / ES3），不使用现代浏览器特性。
- 设备与进程信息随环境、驱动、权限变化；受保护进程路径可能为空（`—`）。
- 主应用与兼容版都是绿色文件，无代码签名或自动更新；`P98SETUP.EXE` 是可选的 IExpress + Advanced INF 安装壳，依赖系统的 `advpack.dll`、`rundll32.exe` 与 `mshta.exe`，安装时会写入 Program Files、HKLM 卸载键和当前用户的开始菜单程序组；在 Windows 10/11 上双击会因文件名中的 `SETUP` 触发 UAC，需要同意提权。SmartScreen、AppLocker、WDAC 等策略可能直接拦截 `.hta`、自解压 EXE 或其子进程。
- 属技术演示与怀旧实验，不建议用于生产环境。

## 参考与记录

- [CHANGELOG.md — 演进记录与 Win98 实测哈希](CHANGELOG.md)
- [Microsoft Learn — Introduction to HTML Applications (HTAs)](https://learn.microsoft.com/en-us/previous-versions/ms536496(v=vs.85))
- [Microsoft Learn — HTA:APPLICATION Object](https://learn.microsoft.com/en-us/previous-versions/ms536495(v=vs.85))
- [MITRE ATT&CK — T1218.005: Mshta](https://attack.mitre.org/techniques/T1218/005/)
- [Wikipedia — HTML Application](https://en.wikipedia.org/wiki/HTML_Application)
- [MIT + No Capture License (MITNC-1.1)](https://github.com/the-shop/mitnc)

## 许可

采用 **MITNC-1.1**（`LicenseRef-MITNC-1.1`，MIT + No Capture License 1.1），Copyright (c) 2026 smallg0at。它**不是** NonCommercial 许可，也不是 OSI 开源许可：在 MIT 授权外加入了 No Capture 排除条款，并保留 TDM 相关权利（EU 2019/790 Art. 4(3) 及同类法规）。详见 [`LICENSE`](LICENSE)。
