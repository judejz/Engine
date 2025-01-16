#ifndef APP_H
#define APP_H

#include <string>
#include <map>
#include <vector>
#include <memory>
#include <functional>

#include "widget.h"
#include "theme.h"
#include "route.h"
#include "scroll_behavior.h"
#include "localizations.h"
#include "shortcuts.h"
#include "actions.h"
#include "restoration_scope.h"

class CupertinoApp : public StatefulWidget {
public:
    CupertinoApp({
        Key key = Key(),
        GlobalKey<NavigatorState> navigatorKey = nullptr,
        Widget home = nullptr,
        CupertinoThemeData theme = nullptr,
        std::map<std::string, std::function<Widget(BuildContext)>> routes = {},
        std::string initialRoute = "",
        std::function<Route(RouteSettings)> onGenerateRoute = nullptr,
        std::function<std::vector<Route>(std::string)> onGenerateInitialRoutes = nullptr,
        std::function<Route(RouteSettings)> onUnknownRoute = nullptr,
        std::function<bool(NavigationNotification)> onNavigationNotification = nullptr,
        std::vector<NavigatorObserver> navigatorObservers = {},
        std::function<Widget(BuildContext, Widget)> builder = nullptr,
        std::string title = "",
        std::function<std::string(BuildContext)> onGenerateTitle = nullptr,
        Color color = nullptr,
        Locale locale = nullptr,
        std::vector<LocalizationsDelegate> localizationsDelegates = {},
        std::function<Locale(std::vector<Locale>, std::vector<Locale>)> localeListResolutionCallback = nullptr,
        std::function<Locale(Locale, std::vector<Locale>)> localeResolutionCallback = nullptr,
        std::vector<Locale> supportedLocales = {Locale("en", "US")},
        bool showPerformanceOverlay = false,
        bool checkerboardRasterCacheImages = false,
        bool checkerboardOffscreenLayers = false,
        bool showSemanticsDebugger = false,
        bool debugShowCheckedModeBanner = true,
        std::map<ShortcutActivator, Intent> shortcuts = {},
        std::map<std::type_index, Action<Intent>> actions = {},
        std::string restorationScopeId = "",
        ScrollBehavior scrollBehavior = nullptr,
        bool useInheritedMediaQuery = false
    });

    CupertinoApp.router({
        Key key = Key(),
        RouteInformationProvider routeInformationProvider = nullptr,
        RouteInformationParser<Object> routeInformationParser = nullptr,
        RouterDelegate<Object> routerDelegate = nullptr,
        BackButtonDispatcher backButtonDispatcher = nullptr,
        RouterConfig<Object> routerConfig = nullptr,
        CupertinoThemeData theme = nullptr,
        std::function<Widget(BuildContext, Widget)> builder = nullptr,
        std::string title = "",
        std::function<std::string(BuildContext)> onGenerateTitle = nullptr,
        std::function<bool(NavigationNotification)> onNavigationNotification = nullptr,
        Color color = nullptr,
        Locale locale = nullptr,
        std::vector<LocalizationsDelegate> localizationsDelegates = {},
        std::function<Locale(std::vector<Locale>, std::vector<Locale>)> localeListResolutionCallback = nullptr,
        std::function<Locale(Locale, std::vector<Locale>)> localeResolutionCallback = nullptr,
        std::vector<Locale> supportedLocales = {Locale("en", "US")},
        bool showPerformanceOverlay = false,
        bool checkerboardRasterCacheImages = false,
        bool checkerboardOffscreenLayers = false,
        bool showSemanticsDebugger = false,
        bool debugShowCheckedModeBanner = true,
        std::map<ShortcutActivator, Intent> shortcuts = {},
        std::map<std::type_index, Action<Intent>> actions = {},
        std::string restorationScopeId = "",
        ScrollBehavior scrollBehavior = nullptr,
        bool useInheritedMediaQuery = false
    });

    static HeroController createCupertinoHeroController();

protected:
    State<CupertinoApp> createState() override;

private:
    GlobalKey<NavigatorState> navigatorKey;
    Widget home;
    CupertinoThemeData theme;
    std::map<std::string, std::function<Widget(BuildContext)>> routes;
    std::string initialRoute;
    std::function<Route(RouteSettings)> onGenerateRoute;
    std::function<std::vector<Route>(std::string)> onGenerateInitialRoutes;
    std::function<Route(RouteSettings)> onUnknownRoute;
    std::function<bool(NavigationNotification)> onNavigationNotification;
    std::vector<NavigatorObserver> navigatorObservers;
    RouteInformationProvider routeInformationProvider;
    RouteInformationParser<Object> routeInformationParser;
    RouterDelegate<Object> routerDelegate;
    BackButtonDispatcher backButtonDispatcher;
    RouterConfig<Object> routerConfig;
    std::function<Widget(BuildContext, Widget)> builder;
    std::string title;
    std::function<std::string(BuildContext)> onGenerateTitle;
    Color color;
    Locale locale;
    std::vector<LocalizationsDelegate> localizationsDelegates;
    std::function<Locale(std::vector<Locale>, std::vector<Locale>)> localeListResolutionCallback;
    std::function<Locale(Locale, std::vector<Locale>)> localeResolutionCallback;
    std::vector<Locale> supportedLocales;
    bool showPerformanceOverlay;
    bool checkerboardRasterCacheImages;
    bool checkerboardOffscreenLayers;
    bool showSemanticsDebugger;
    bool debugShowCheckedModeBanner;
    std::map<ShortcutActivator, Intent> shortcuts;
    std::map<std::type_index, Action<Intent>> actions;
    std::string restorationScopeId;
    ScrollBehavior scrollBehavior;
    bool useInheritedMediaQuery;
};

class _CupertinoAppState : public State<CupertinoApp> {
public:
    void initState() override;
    void dispose() override;
    Widget build(BuildContext context) override;

private:
    HeroController _heroController;
    bool _usesRouter;

    std::vector<LocalizationsDelegate> _localizationsDelegates;
    Widget _inspectorSelectButtonBuilder(BuildContext context, std::function<void()> onPressed);
    WidgetsApp _buildWidgetApp(BuildContext context);
};

#endif // APP_H