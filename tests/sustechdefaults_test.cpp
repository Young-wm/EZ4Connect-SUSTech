#include <QCoreApplication>
#include <QDebug>
#include <QSettings>
#include <QTemporaryDir>

#include "application/defaultsettings.h"
#include "application/sustechpreset.h"
#include "infrastructure/coreprocess/corecommandbuilder.h"
#include "infrastructure/settings/settingsprofileloader.h"

// 南科大默认配置：合并上游后若被改回别的学校的值，这里会失败。
namespace
{
template <typename T>
bool expectEqual(const char *name, const T &actual, const T &expected)
{
    if (actual == expected)
    {
        return true;
    }
    qCritical() << name << "expected" << expected << "but got" << actual;
    return false;
}

bool resetsToSustechDefaults()
{
    QTemporaryDir directory;
    if (!directory.isValid())
    {
        qCritical() << "Unable to create temporary directory";
        return false;
    }

    QSettings settings(directory.filePath("profile.ini"), QSettings::IniFormat);
    DefaultSettings::reset(settings);

    const ConnectionProfile profile = SettingsProfileLoader::load(
        settings,
        "default",
        "12345678",
        "password"
    );

    bool ok = true;
    ok &= expectEqual("server", profile.endpoint.server, QStringLiteral("vpn.sustech.edu.cn"));
    ok &= expectEqual("port", profile.endpoint.port, 443);
    ok &= expectEqual("protocol", profile.endpoint.protocol, QStringLiteral("easyconnect"));
    // 实测必须关闭 ZJU 专用配置，否则会强制把 *.zju.edu.cn 等规则加进来
    ok &= expectEqual("disableZjuConfig", profile.behavior.disableZjuConfig, true);
    // 默认用公网 DNS 解析 VPN 服务器，避免离开校园网后 DNS 缓存仍指向内网地址
    ok &= expectEqual("localDnsServer", profile.dns.localDnsServer, QStringLiteral("223.5.5.5"));
    ok &= expectEqual(
        "autoSetProxy",
        settings.value("Common/AutoSetProxy").toBool(),
        false
    );
    return ok;
}

bool hasOptionValue(const QStringList &arguments, const QString &option, const QString &value)
{
    const qsizetype index = arguments.indexOf(option);
    return index >= 0 && index + 1 < arguments.size() && arguments.at(index + 1) == value;
}

// 默认配置生成的核心命令行，应与 2026-12-17 手动实测通过的参数一致
bool buildsVerifiedCoreArguments()
{
    QTemporaryDir directory;
    if (!directory.isValid())
    {
        return false;
    }
    QSettings settings(directory.filePath("profile.ini"), QSettings::IniFormat);
    DefaultSettings::reset(settings);
    const ConnectionProfile profile = SettingsProfileLoader::load(settings, "default", "12345678", "password");
    const QStringList arguments = CoreCommandBuilder::build(profile).arguments;

    bool ok = true;
    ok &= hasOptionValue(arguments, "-protocol", "easyconnect");
    ok &= hasOptionValue(arguments, "-server", "vpn.sustech.edu.cn");
    ok &= hasOptionValue(arguments, "-port", "443");
    ok &= hasOptionValue(arguments, "-local-dns-server", "223.5.5.5");
    ok &= arguments.contains("-disable-zju-config");
    if (!ok)
    {
        qCritical() << "unexpected core arguments:" << arguments;
    }
    return ok;
}

bool backupServersArePublicAddresses()
{
    bool ok = expectEqual(
        "backup count",
        SustechPreset::BackupServerAddresses.size(),
        qsizetype(2)
    );
    for (const QString &address : SustechPreset::BackupServerAddresses)
    {
        if (address.startsWith("10.") || address.startsWith("172.") || address.startsWith("192.168."))
        {
            qCritical() << "backup server must be a public address:" << address;
            ok = false;
        }
    }
    return ok;
}
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    return resetsToSustechDefaults()
        && buildsVerifiedCoreArguments()
        && backupServersArePublicAddresses() ? 0 : 1;
}
