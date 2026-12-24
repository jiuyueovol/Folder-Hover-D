# Folder Hover D

**Windows Explorer · Windhawk · v1.3.0 · MIT**

悬停在文件夹上，查看目录大小、当前层项目数和文件类型占比。图片始终用橙色，视频始终用蓝色。可以自选颜色，最多显示八类。

A Windows Explorer hover card with asynchronous folder statistics, a configurable donut chart and short-lived local caching. Based on HaVeN80’s File Hover Info.

<img src="docs/preview.png" width="395" alt="视频和图片按体积分类"> <img src="docs/categories.png" width="395" alt="展示八种类别的示例数据">

*示例由测试程序使用 Direct2D 离屏绘制，采用模拟占比。*

## 安装 / Install

1. 安装 [Windhawk](https://windhawk.net/) 并选择开发工具。若已启用原版 File Hover Info，请先停用它，避免重复提示。
2. 在本地模组编辑器中用 [完整源码](src/folder-hover-d.wh.cpp) 替换模板，编译后启用。使用 Windhawk 2 CLI 时，可在仓库根目录执行以下命令（需将 CLI 加入 PATH）。
3. 保持 Windhawk 运行，在普通目录或桌面试用。关闭此模组即可恢复系统提示。便携版若需重启后继续使用，请开启登录自启动。

Install Windhawk with development tools, disable the original File Hover Info mod and compile the complete source as a local mod. Alternatively run this from the repository root using Windhawk 2 CLI.

```powershell
windhawk-cli.exe mod install --file src/folder-hover-d.wh.cpp
```

## 设置

| 选项 | 默认 | 说明 |
| --- | --- | --- |
| 悬停延迟 | 200 ms | 触发等待时间，目录扫描另计 |
| 缓存 | 15 秒 | 0 关闭，最长 120 秒，每个 Explorer 进程最多缓存 12 个本地目录 |
| 图例行数 | 3 | 可设 3–8，超出时预留一行给“其他” |
| 分类颜色 | 8 种 | 每类可设置 #RRGGBB，格式无效时使用默认颜色 |
| 统计预算 | 10 秒 | 超时或无法完整读取时标明部分结果，不缓存部分结果 |
| Everything 1.5 | 关闭 | 仅本机预估，非必要依赖 |

选择 English 可切换基础字段和图表英文标签，其他非中文语言的图表使用英文。关闭环形图可显示文字大小。卡片展示当前层可见项目数，大小按子目录递归统计逻辑字节，包括隐藏文件。目录联接与目录符号链接不向下遍历，硬链接可能重复计算。磁盘根目录显示可用空间。分类依据扩展名，部分格式存在歧义。百分比独立舍入，合计可能略偏离 100%。

## V1.3 工作方式

- 当前层计数、文件名预览和递归统计在后台计算。每进程最多两个并发扫描，快速移动时取消过期请求，只保留最新等待项。
- 本地固定盘监听目录树的名称、写入、大小和属性变更。在下次读取前丢弃失效结果，悬停期间检测到变化也会重新计算。无法建立监听时不缓存。计数超过 2 万项或约 300 ms 会截断，网络或设备 I/O 可能超出预算。
- 桌面列表优先按实际命中项解析。资源管理器无法确定同名项目时跳过卡片，避免错显其他文件。主页、图库等虚拟视图不保证可用。极大视图下校验显示名仍可能耗时。
- 可选 Everything 1.5 功能通过本地命名管道向默认实例或 1.5a 实例查询目录大小。仅在开启时将本地文件夹路径发给该服务。索引结果先标为预估，分类和最终大小仍来自扫描。未安装、索引不可用或查询超时自动回退。实现参考 [Everything SDK](https://www.voidtools.com/support/everything/sdk/) 及 [Windhawk 中的 Everything 1.5 协议用例](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/explorer-details-better-file-sizes.wh.cpp)。

## 测试 / Tests

在干净的仓库根目录使用 Visual Studio x64 Developer PowerShell 和 Windows SDK 运行 `.\tests\run.ps1`。测试程序通过替身提供 Windhawk 设置与钩子，创建临时文件、模拟本机索引服务，并验证递归统计、超时、空目录、大小写、颜色像素、变更失效、2,048 文件扫描和 50 次连续切换。测试输出放在 build 目录。重新运行前请移走上次生成的 build 目录。

The harness uses synthetic data and a local mock IPC endpoint. A live Everything installation, remote shares, long-running memory use and mixed-DPI displays have not been validated.

## 来源与许可

基于 [HaVeN80 的 File Hover Info 1.2.0](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/file-hover-info.wh.cpp) 修改，上游 Git blob 为 `0c8969561e6e31d2bd07fd9f54aa2952aaf52018`。根据[上游仓库许可说明](https://github.com/ramensoftware/windhawk-mods#readme)，未单独标注许可的模组采用 [MIT](LICENSE)。本项目为独立修改版。
