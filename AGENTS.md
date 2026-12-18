# EZ4Connect-SUSTech 项目约定

基于 [chenx-dust/EZ4Connect](https://github.com/chenx-dust/EZ4Connect)（GPL-3.0）做南方科技大学定制，核心为 [Mythologyli/zju-connect](https://github.com/Mythologyli/zju-connect)（AGPL-3.0）。非学校官方项目，不使用校徽等官方标识。

## 南科大 VPN 实测事实（2026-12-17，zju-connect v1.3.1）

- 协议：深信服 EasyConnect（服务端 M7.x，`/por/login_auth.csp`），不是 aTrust；aTrust 接口 404。
- 地址：`vpn.sustech.edu.cn:443`；校内 DNS 解析为 `10.23.255.6`，校外为公网。备用公网入口 `116.7.234.50`、`110.65.147.50`。
- 认证：账号密码（用户名为学号，密码是 VPN 系统密码，可能与 CAS 不同），无图形验证码、无二次认证。
- 必需参数：`--protocol easyconnect --disable-zju-config`。登录时 `conf.csp` 里没有线路列表（日志 `empty line list`），不影响使用。
- 服务端声明的加密套件是 AES128-SHA，但 zju-connect 写死的 RC4-SHA 握手照样成功，不需要改核心。
- 服务端下发 DNS：`172.18.1.92` / `172.18.1.93`。
- 资源范围很宽：校内站点、知网、百度等测试域名都走了 VPN，出口 IP 落在 `116.7.234.0/24`（深圳电信）。所以「设置系统代理」会让用户全部网页流量都绕学校出口，客户端默认应只代理校内域名和数据库站点，其余直连。
- 保活：UDP KeepAlive 正常；服务端不支持 `update_session`，zju-connect 会自动停止这一项保活。
- 校内与校外（手机热点、联通蜂窝）都已实测通过：登录、SOCKS5/HTTP 代理访问教务系统、图书馆、CAS、知网均返回 200。校外的数据通道连 `110.65.147.50:443`。
- 图形界面端到端（2026-12-18，本地 Release 构建，默认配置只填学号和密码）：连接成功，SOCKS5 `11080` 和 HTTP `11081` 访问教务系统、图书馆、CAS、知网都返回 200。核心参数为 `-disable-multi-line -disable-zju-config -remote-dns-server auto -local-dns-server 223.5.5.5 -disable-keep-alive`。
- 应用日志 `%LOCALAPPDATA%\EZ4Connect-SUSTech\logs\ez4connect.log` 有缓冲，程序退出时才写盘；运行中要看界面上的「运行日志」。
- 坑：刚从校园网切到别的网络时，系统或路由器的 DNS 缓存仍把 `vpn.sustech.edu.cn` 解析成内网的 `10.23.255.6`，导致连不上。用 `--local-dns-server 223.5.5.5` 走公网 DNS 可以避开。客户端应默认这样做，或在连接失败时自动改用备用 IP。

## 与上游的关系

- `upstream` 远程是 `chenx-dust/EZ4Connect`（默认分支 `master`），本仓库在 `main`。跟进上游用 `git fetch upstream && git merge upstream/master`，不要 rebase（已合入上游完整历史）。
- 南科大改动尽量集中，减少合并冲突：
  - 参数常量：`application/sustechpreset.h`（默认值、备用入口、提示文案、申请链接）
  - 应用名与仓库：`application/applicationconstants.h`。`ApplicationName` 改成 `EZ4Connect-SUSTech`，让配置目录和单实例锁与原版 EZ4Connect 分开，两者可以同时安装
  - 配色：`resource/mainwindow-light.qss`、`resource/mainwindow-dark.qss` 只改了颜色值。合并上游样式时，蓝色系颜色要按下面的配色表换掉
  - 图标：由 `scripts/make-icon.py`（Pillow）生成 `resource/icon.png/.ico/.icns`。不要使用学校校徽或官方标识
- CI（`.github/workflows/build.yml`）在 `main` 上触发；发布包名取仓库名。没有配置 `MACOS_CERT_P12` 时跳过 macOS 签名和公证；上游的 AUR 发布步骤已删除。

## 配色

取自南科大官网与图书馆网站的 CSS：主青 `#2BB7B3`，深青 `#0D6E69`（主按钮，白字对比度约 5.8:1）、`#003F43`（标题），强调橙 `#F08936`。主青 `#2BB7B3` 配白字对比度不够，只用作装饰色（顶部色条、焦点边框、深色模式主按钮配深色字）。

## 构建（Windows）

需要 Qt 6.10.3 `win64_msvc2022_64`（含 qt5compat、qtpositioning、qtwebchannel、qtwebengine）和 MSVC 2022。VS2019 不行，Qt 6.10 的预编译包要求 v143 工具集。本机的 Qt 装在 `D:\Qt\6.10.3\msvc2022_64`，用 aqtinstall 安装。清华镜像曾出现半同步导致校验失败的情况，此时改用官方源（经本地代理）。CMake、Ninja、aqt 用 `uv tool install` 安装。

## 本地验证工具

`.verify/`（已写入 `.git/info/exclude`，不入库）：`bin/zju-connect.exe` 与 `start-sustech.ps1`（可加 `-LocalDns 223.5.5.5`）。脚本在终端里交互读取学号和密码，经环境变量 `ZJU_CONNECT_PASSWORD` 传入，不落盘；SOCKS5 监听 `127.0.0.1:1080`，HTTP 监听 `127.0.0.1:1081`，日志写入 `.verify/zju-connect.log`（UTF-16）。
