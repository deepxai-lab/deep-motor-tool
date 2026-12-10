#pragma once
#include <QString>

namespace studio {

class HostConfiguration final {
  public:
    static QString filePath();
    static int angleErrorQueryHz();
    static int angleErrorQueryHz(const QString& path);
};

} // 命名空间 studio
