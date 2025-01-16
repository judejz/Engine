#include "app.h"

CupertinoApp::CupertinoApp({
    Key key,
    GlobalKey<NavigatorState> navigatorKey,
    Widget home,
    CupertinoThemeData theme,
    std::map<std::string, std::function<Widget(BuildContext)>> routes,
    std::string initialRoute,
    std::function<Route(RouteSettings)> onGenerateRoute,
    std::function<std::vector<Route>(std::string)> onGenerateInitialRoutes,
    std::function<Route(RouteSettings)> onUnknownRoute,
    std::function<bool(NavigationNotification)> onNavigationNotification,
    std::vector<NavigatorObserver> navigatorObservers,
    std::function<Widget(BuildContext, Widget)> builder,
    std::string title,
    std::function<std::string(BuildContext)> onGenerateTitle,
    Color color,
    Locale locale,
    std::vector<LocalizationsDelegate> localizationsDelegates,
    std::function<Locale(std::vector<Locale>, std::vector<Locale>)> localeListResolutionCallback,
    std::function<Locale(Locale, std::vector<Locale>)> localeResolutionCallback,
    std::vector<Locale> supportedLocales,
    bool showPerformanceOverlay,
    bool checkerboardRasterCacheImages,
    bool checkerboardOffscreenLayers,
    bool showSemanticsDebugger,
    bool debugShowCheckedModeBanner,
    std::map<ShortcutActivator, Intent> shortcuts,
    std::map<std::type_index, Action<Intent>> actions,
    std::string restorationScopeId,
    ScrollBehavior scrollBehavior,
    bool useInheritedMediaQuery
}) : StatefulWidget(key),
    navigatorKey(navigatorKey),
    home(home),
    theme(theme),
    routes(routes),
    initialRoute(initialRoute),
    onGenerateRoute(onGenerateRoute),
    onGenerateInitialRoutes(onGenerateInitialRoutes),
    onUnknownRoute(onUnknownRoute),
    onNavigationNotification(onNavigationNotification),
    navigatorObservers(navigatorObservers),
    routeInformationProvider(nullptr),
    routeInformationParser(nullptr),
    routerDelegate(nullptr),
    backButtonDispatcher(nullptr),
    routerConfig(nullptr),
    builder(builder),
    title(title),
    onGenerateTitle(onGenerateTitle),
    color(color),
    locale(locale),
    localizationsDelegates(localizationsDelegates),
    localeListResolutionCallback(localeListResolutionCallback),
    localeResolutionCallback(localeResolutionCallback),
    supportedLocales(supportedLocales),
    showPerformanceOverlay(showPerformanceOverlay),
    checkerboardRasterCacheImages(checkerboardRasterCacheImages),
    checkerboardOffscreenLayers(checkerboardOffscreenLayers),
    showSemanticsDebugger(showSemanticsDebugger),
    debugShowCheckedModeBanner(debugShowCheckedModeBanner),
    shortcuts(shortcuts),
    actions(actions),
    restorationScopeId(restorationScopeId),
    scrollBehavior(scrollBehavior),
    useInheritedMediaQuery(useInheritedMediaQuery) {}

CupertinoApp::CupertinoApp.router({
    Key key,
    RouteInformationProvider routeInformationProvider,
    RouteInformationParser<Object> routeInformationParser,
    RouterDelegate<Object> routerDelegate,
    BackButtonDispatcher backButtonDispatcher,
    RouterConfig<Object> routerConfig,
    CupertinoThemeData theme,
    std::function<Widget(BuildContext, Widget)> builder,
    std::string title,
    std::function<std::string(BuildContext)> onGenerateTitle,
    std::function<bool(NavigationNotification)> onNavigationNotification,
    Color color,
    Locale locale,
    std::vector<LocalizationsDelegate> localizationsDelegates,
    std::function<Locale(std::vector<Locale>, std::vector<Locale>)> localeListResolutionCallback,
    std::function<Locale(Locale, std::vector<Locale>)> localeResolutionCallback,
    std::vector<Locale> supportedLocales,
    bool showPerformanceOverlay,
    bool checkerboardRasterCacheImages,
    bool checkerboardOffscreenLayers,
    bool showSemanticsDebugger,
    bool debugShowCheckedModeBanner,
    std::map<ShortcutActivator, Intent> shortcuts,
    std::map<std::type_index, Action<Intent>> actions,
    std::string restorationScopeId,
    ScrollBehavior scrollBehavior,
    bool useInheritedMediaQuery
}) : StatefulWidget(key),
    navigatorKey(nullptr),
    home(nullptr),
    theme(theme),
    routes(nullptr),
    initialRoute(nullptr),
    onGenerateRoute(nullptr),
    onGenerateInitialRoutes(nullptr),
    onUnknownRoute(nullptr),
    onNavigationNotification(onNavigationNotification),
    navigatorObservers(nullptr),
    routeInformationProvider(routeInformationProvider),
    routeInformationParser(routeInformationParser),
    routerDelegate(routerDelegate),
    backButtonDispatcher(backButtonDispatcher),
    routerConfig(routerConfig),
    builder(builder),
    title(title),
    onGenerateTitle(onGenerateTitle),
    color(color),
    locale(locale),
    localizationsDelegates(localizationsDelegates),
    localeListResolutionCallback(localeListResolutionCallback),
    localeResolutionCallback(localeResolutionCallback),
    supportedLocales(supportedLocales),
    showPerformanceOverlay(showPerformanceOverlay),
    checkerboardRasterCacheImages(checkerboardRasterCacheImages),
    checkerboardOffscreenLayers(checkerboardOffscreenLayers),
    showSemanticsDebugger(showSemanticsDebugger),
    debugShowCheckedModeBanner(debugShowCheckedModeBanner),
    shortcuts(shortcuts),
    actions(actions),
    restorationScopeId(restorationScopeId),
    scrollBehavior(scrollBehavior),
    useInheritedMediaQuery(useInheritedMediaQuery) {}

HeroController CupertinoApp::createCupertinoHeroController() {
    return HeroController();
}

State<CupertinoApp> CupertinoApp::createState() {
    return _CupertinoAppState();
}

void _CupertinoAppState::initState() {
    _heroController = CupertinoApp.createCupertinoHeroController();
    _usesRouter = widget.routerDelegate != nullptr || widget.routerConfig != nullptr;
}

void _CupertinoAppState::dispose() {
    _heroController.dispose();
    State<CupertinoApp>::dispose();
}

std::vector<LocalizationsDelegate> _CupertinoAppState::_localizationsDelegates {
    if (widget.localizationsDelegates != nullptr) {
        return widget.localizationsDelegates;
    }
    return {DefaultCupertinoLocalizations.delegate};
}

Widget _CupertinoAppState::_inspectorSelectButtonBuilder(BuildContext context, std::function<void()> onPressed) {
    return CupertinoButton.filled(
        padding: EdgeInsets.zero,
        onPressed: onPressed,
        child: Icon(
            CupertinoIcons.search,
            size: 28.0,
            color: CupertinoColors.white
        )
    );
}

WidgetsApp _CupertinoAppState::_buildWidgetApp(BuildContext context) {
    CupertinoThemeData effectiveThemeData = CupertinoTheme.of(context);
    Color color = CupertinoDynamicColor.resolve(widget.color ?? effectiveThemeData.primaryColor, context);

    if (_usesRouter) {
        return WidgetsApp.router(
            key: GlobalObjectKey(this),
            routeInformationProvider: widget.routeInformationProvider,
            routeInformationParser: widget.routeInformationParser,
            routerDelegate: widget.routerDelegate,
            routerConfig: widget.routerConfig,
            backButtonDispatcher: widget.backButtonDispatcher,
            onNavigationNotification: widget.onNavigationNotification,
            builder: widget.builder,
            title: widget.title,
            onGenerateTitle: widget.onGenerateTitle,
            textStyle: effectiveThemeData.textTheme.textStyle,
            color: color,
            locale: widget.locale,
            localizationsDelegates: _localizationsDelegates,
            localeResolutionCallback: widget.localeResolutionCallback,
            localeListResolutionCallback: widget.localeListResolutionCallback,
            supportedLocales: widget.supportedLocales,
            showPerformanceOverlay: widget.showPerformanceOverlay,
            checkerboardRasterCacheImages: widget.checkerboardRasterCacheImages,
            checkerboardOffscreenLayers: widget.checkerboardOffscreenLayers,
            showSemanticsDebugger: widget.showSemanticsDebugger,
            debugShowCheckedModeBanner: widget.debugShowCheckedModeBanner,
            inspectorSelectButtonBuilder: _inspectorSelectButtonBuilder,
            shortcuts: widget.shortcuts,
            actions: widget.actions,
            restorationScopeId: widget.restorationScopeId
        );
    }

    return WidgetsApp(
        key: GlobalObjectKey(this),
        navigatorKey: widget.navigatorKey,
        navigatorObservers: widget.navigatorObservers,
        pageRouteBuilder: [](RouteSettings settings, std::function<Widget(BuildContext)> builder) {
            return CupertinoPageRoute(settings: settings, builder: builder);
        },
        home: widget.home,
        routes: widget.routes,
        initialRoute: widget.initialRoute,
        onGenerateRoute: widget.onGenerateRoute,
        onGenerateInitialRoutes: widget.onGenerateInitialRoutes,
        onUnknownRoute: widget.onUnknownRoute,
        onNavigationNotification: widget.onNavigationNotification,
        builder: widget.builder,
        title: widget.title,
        onGenerateTitle: widget.onGenerateTitle,
        textStyle: effectiveThemeData.textTheme.textStyle,
        color: color,
        locale: widget.locale,
        localizationsDelegates: _localizationsDelegates,
        localeResolutionCallback: widget.localeResolutionCallback,
        localeListResolutionCallback: widget.localeListResolutionCallback,
        supportedLocales: widget.supportedLocales,
        showPerformanceOverlay: widget.showPerformanceOverlay,
        checkerboardRasterCacheImages: widget.checkerboardRasterCacheImages,
        checkerboardOffscreenLayers: widget.checkerboardOffscreenLayers,
        showSemanticsDebugger: widget.showSemanticsDebugger,
        debugShowCheckedModeBanner: widget.debugShowCheckedModeBanner,
        inspectorSelectButtonBuilder: _inspectorSelectButtonBuilder,
        shortcuts: widget.shortcuts,
        actions: widget.actions,
        restorationScopeId: widget.restorationScopeId
    );
}

Widget _CupertinoAppState::build(BuildContext context) {
    CupertinoThemeData effectiveThemeData = (widget.theme ?? CupertinoThemeData()).resolveFrom(context);

    return ScrollConfiguration(
        behavior: widget.scrollBehavior ?? CupertinoScrollBehavior(),
        child: CupertinoUserInterfaceLevel(
            data: CupertinoUserInterfaceLevelData.base,
            child: CupertinoTheme(
                data: effectiveThemeData,
                child: DefaultSelectionStyle(
                    selectionColor: effectiveThemeData.primaryColor.withOpacity(0.2),
                    cursorColor: effectiveThemeData.primaryColor,
                    child: HeroControllerScope(
                        controller: _heroController,
                        child: Builder(
                            builder: _buildWidgetApp
                        )
                    )
                )
            )
        )
    );
}