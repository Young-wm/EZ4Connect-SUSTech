#ifndef SUSTECHPRESET_H
#define SUSTECHPRESET_H

#include <QString>
#include <QStringList>

// 南方科技大学 VPN 的默认参数。实测依据见仓库根目录 AGENTS.md。
// 与上游 EZ4Connect 的差异尽量集中在这里，方便合并上游更新。
namespace SustechPreset
{
const inline QString ServerAddress("vpn.sustech.edu.cn");
constexpr inline int ServerPort = 443;
const inline QString Protocol("easyconnect");

// 刚离开校园网时，系统 DNS 缓存可能仍把 VPN 域名解析为内网地址，
// 因此默认用公网 DNS 解析服务器地址。
const inline QString LocalDnsServer("223.5.5.5");

// 公网备用入口，域名无法解析或被缓存污染时可直接填写。
const inline QStringList BackupServerAddresses{
    QStringLiteral("110.65.147.50"),
    QStringLiteral("116.7.234.50"),
};

const inline QString UsernameHint("学号（8 位）");
const inline QString PasswordHint("VPN 系统密码（可能与 CAS 密码不同）");
const inline QString ApplyVpnUrl("https://sustech.online/service/network/apply-for-vpn/");
const inline QString OfficialVpnUrl("https://vpn.sustech.edu.cn/");
}

#endif // SUSTECHPRESET_H
