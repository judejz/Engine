#include "cupertino_theme.h"

// 默认的 CupertinoThemeData 实现
class DefaultCupertinoThemeData : public CupertinoThemeData {
public:
    DefaultCupertinoThemeData()
        : CupertinoThemeData(
            Color(0, 122, 255), // systemBlue
            Color(255, 255, 255), // systemBackground
            CupertinoTextThemeData(Color(0, 0, 0), Color(142, 142, 147), Color(0, 122, 255)),
            Color(255, 255, 255), // systemBackground
            Color(255, 255, 255), // systemBackground
            false
        ) {}
};