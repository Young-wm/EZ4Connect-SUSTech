# EZ4Connect 南科大版

<div align="center">
<img src="resource/icon.png" width="128px">

**南方科技大学 VPN 的第三方开源客户端**

不用 IE、不用装深信服控件、不用在 Chrome 里输 `thisisunsafe`，填学号和 VPN 密码就能连。

[![Build](https://github.com/Young-wm/EZ4Connect-SUSTech/actions/workflows/build.yml/badge.svg)](https://github.com/Young-wm/EZ4Connect-SUSTech/actions/workflows/build.yml)
[![Release](https://img.shields.io/github/v/release/Young-wm/EZ4Connect-SUSTech)](https://github.com/Young-wm/EZ4Connect-SUSTech/releases)
[![License](https://img.shields.io/github/license/Young-wm/EZ4Connect-SUSTech)](LICENSE)
</div>

> 本项目不是学校官方软件，与南方科技大学及信息技术服务中心无关。请遵守学校的 VPN 使用规定。

## 和官方客户端比有什么不同

- **开箱即用**：服务器地址、协议、DNS 都按南科大预设好，首次打开跟着配置引导填学号和密码即可。
- **离开校园网也能马上连**：刚从校园网切到热点或家里网络时，系统 DNS 缓存常把 `vpn.sustech.edu.cn` 解析成内网地址导致连不上。本客户端默认用公网 DNS 解析服务器，并在引导里提供公网备用入口。
- **不接管整台电脑**：默认只开本地代理（SOCKS5 `127.0.0.1:11080`、HTTP `127.0.0.1:11081`），需要时再一键设置系统代理；也可以配合 Clash / Mihomo 分流。
- **跨平台**：Windows、macOS、Linux 都有安装包，界面使用南科大配色，支持浅色和深色模式。

## 下载与使用

在 [Releases](https://github.com/Young-wm/EZ4Connect-SUSTech/releases) 下载对应系统的安装包：

- **Windows**：下载 `EZ4Connect-SUSTech-vX.X.X-windows-x64.zip`，解压后双击 `EZ4Connect.exe`。如果提示缺少 DLL，先安装 [Microsoft Visual C++ 可再发行程序包](https://aka.ms/vs/17/release/vc_redist.x64.exe)。
- **macOS**：下载 `EZ4Connect-SUSTech-vX.X.X-macos-ARCH.dmg`，把应用拖到「应用程序」。安装包没有经过 Apple 公证，首次打开前在终端执行：
  ```bash
  sudo xattr -rd com.apple.quarantine /Applications/EZ4Connect-SUSTech.app
  ```
- **Linux**：下载 `EZ4Connect-SUSTech-vX.X.X-linux-ARCH.AppImage`，`chmod +x` 后运行。

首次启动后：

1. 跟随配置引导，用户名填 **学号**，密码填 **VPN 系统密码**（可能与 CAS 统一认证的密码不同）；
2. 点击「连接服务器」；
3. 浏览器访问校内资源前，点击「设置系统代理」，或在浏览器 / Clash 中使用上面的本地代理端口。

### 还没有 VPN 账号？

南科大的 VPN 账号需要单独申请：下载申请表，请生活导师或辅导员签字后发送到 its@sustech.edu.cn。详见南科手册的[申请回校 VPN](https://sustech.online/service/network/apply-for-vpn/)。

## 常见问题

**连不上服务器？** 先确认账号已开通、密码是 VPN 系统密码。如果刚切换过网络，可在配置引导的「服务器」一步改用备用入口 `110.65.147.50` 或 `116.7.234.50`。

**想和 Clash / Mihomo 一起用？** 见[高级使用方式](docs/ADVANCED_USAGE.md)。

遇到其他问题欢迎提 [Issue](https://github.com/Young-wm/EZ4Connect-SUSTech/issues)，附上「运行日志」里的内容（发之前删掉学号等个人信息）。

## 开发

本项目基于 [chenx-dust/EZ4Connect](https://github.com/chenx-dust/EZ4Connect) 修改，保留上游完整历史，通过 `upstream` 远程跟进更新。南科大相关的改动尽量集中在 `application/sustechpreset.h`、主题样式和资源文件中。分层与代码归属见[架构说明](docs/ARCHITECTURE.md)，南科大 VPN 的实测参数见 [AGENTS.md](AGENTS.md)。

图标由 `scripts/make-icon.py` 生成，是原创图形，不包含学校校徽。

## 许可证

本项目遵循 [GNU General Public License v3.0](LICENSE)。

## 致谢

- [chenx-dust/EZ4Connect](https://github.com/chenx-dust/EZ4Connect)：本项目的上游，改进的 ZJU-Connect 图形界面
- [Mythologyli/zju-connect](https://github.com/Mythologyli/zju-connect)：VPN 核心，EasyConnect / aTrust 协议的 Go 实现
- [Mythologyli/ZJU-Connect-for-Windows](https://github.com/Mythologyli/ZJU-Connect-for-Windows)
- [lyc8503/EasierConnect](https://github.com/lyc8503/EasierConnect)
- [南科手册](https://sustech.online/)：VPN 申请与使用说明
