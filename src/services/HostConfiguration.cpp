#include "HostConfiguration.h"
#include <QCoreApplication>
#include <QFile>
#include <QSettings>

namespace studio {
namespace {
constexpr int SafeFallbackHz = 100;
constexpr int MaximumDiagnosticHz = 500;
} // 匿名命名空间

QString HostConfiguration::filePath() {
    const QString directory = QCoreApplication::applicationDirPath();
    const QString active = directory + "/config.ini";
    if (!QFile::exists(active)) {
        const QString defaults = directory + "/config.default.ini";
        if (QFile::exists(defaults))
            QFile::copy(defaults, active);
    }
    return active;
}

int HostConfiguration::angleErrorQueryHz() {
    return angleErrorQueryHz(filePath());
}

int HostConfiguration::angleErrorQueryHz(const QString& path) {
    QSettings settings(path, QSettings::IniFormat);
    bool ok = false;
    const int hz = settings.value("periodic_queries/angle_error_hz").toInt(&ok);
    return ok && hz >= 1 && hz <= MaximumDiagnosticHz ? hz : SafeFallbackHz;
}

} // 命名空间 studio
