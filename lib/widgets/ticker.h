#ifndef FLUTTER_LIB_WIDGETS_TICKER_H
#define FLUTTER_LIB_WIDGETS_TICKER_H

#include <set>
#include <memory>
#include <string>
#include <functional>
#include <cassert>
#include "flutter/lib/scheduler/ticker.h"
#include "flutter/lib/foundation/change_notifier.h"

namespace keels {
class RenderTicker;

/// Provides [Ticker] objects that are configured to only tick while the current
/// tree is enabled, as defined by [TickerMode].
///
/// To create an [AnimationController] in a class that uses this mixin, pass
/// `vsync: this` to the animation controller constructor whenever you
/// create a new animation controller.
///
/// If you only have a single [Ticker] (for example only a single
/// [AnimationController]) for the lifetime of your [State], then using a
/// [SingleTickerProviderStateMixin] is more efficient. This is the common case.
class TickerProviderMixin : public TickerProvider {
public:
    virtual ~TickerProviderMixin() = default;
    
    /// Creates a ticker.
    std::unique_ptr<Ticker> createTicker(TickerCallback onTick) override;

    /// Removes a ticker.
    void _removeTicker(std::shared_ptr<RenderTicker> ticker);

    /// Updates the tickers.
    void _updateTickers();

    /// Updates the ticker mode notifier.
    void _updateTickerModeNotifier();

private:
    /// The set of tickers.
    std::set<std::unique_ptr<Ticker>> _tickers;

    /// The ticker mode notifier.
    std::shared_ptr<ValueListenable<bool>> _tickerModeNotifier;
};

/// This class should really be called _DisposingTicker or some such, but this
/// class name leaks into stack traces and error messages and that name would be
/// confusing. Instead we use the less precise but more anodyne "_WidgetTicker",
/// which attracts less attention.
class RenderTicker : public Ticker, public std::enable_shared_from_this<RenderTicker> {
public:
    /// Creates a render ticker.
    RenderTicker(TickerCallback onTick, TickerProviderMixin* creator, const std::string& debugLabel = "");

    /// Disposes the ticker.
    void dispose() override;

private:
    /// The creator of the ticker.
    TickerProviderMixin* _creator;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_TICKER_H
