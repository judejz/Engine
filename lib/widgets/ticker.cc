#include "flutter/lib/widgets/ticker.h"

namespace keels {
std::unique_ptr<Ticker> TickerProviderMixin::createTicker(TickerCallback onTick) {
    if (_tickerModeNotifier == nullptr) {
        // Setup TickerMode notifier before we vend the first ticker.
        _updateTickerModeNotifier();
    }
    assert(_tickerModeNotifier != nullptr);

    if (_tickers.empty()) {
        _tickers = std::set<std::unique_ptr<Ticker>>(); // [FIXME]
    }
    auto result = std::make_unique<RenderTicker>(onTick, this, "created by TickerProviderMixin");
    result->setMuted(!_tickerModeNotifier->getValue());
    auto resultTicker = std::unique_ptr<Ticker>(static_cast<Ticker*>(result.release()));
    _tickers.insert(std::move(resultTicker));
    return resultTicker;
}

void TickerProviderMixin::_removeTicker(std::shared_ptr<RenderTicker> ticker) {
    auto tikerTicker = std::unique_ptr<Ticker>(static_cast<Ticker*>(ticker.get()));
    assert(_tickers.find(tikerTicker) != _tickers.end());
    _tickers.erase(tikerTicker);
}

void TickerProviderMixin::_updateTickers() {
    if (_tickers.empty()) return;

    bool muted = !_tickerModeNotifier->getValue();
    for (auto& ticker : _tickers) {
        ticker->setMuted(muted);
    }
}

void TickerProviderMixin::_updateTickerModeNotifier() {
    // TODO:
    // final ValueListenable<bool> newNotifier = TickerMode.getNotifier(context);
    auto newNotifier = std::make_shared<ValueNotifier<bool>>(true);
    if (newNotifier == _tickerModeNotifier) return;

    if (_tickerModeNotifier) {
        auto listener = std::make_shared<VoidCallback>([this]() { _updateTickers();});
        _tickerModeNotifier->removeListener(listener);
    }
    auto listener = std::make_shared<VoidCallback>([this]() { _updateTickers();});
    newNotifier->addListener(listener);
    _tickerModeNotifier = newNotifier;
}

RenderTicker::RenderTicker(TickerCallback onTick, TickerProviderMixin* creator, const std::string& debugLabel)
    : Ticker(onTick, debugLabel), _creator(creator) {}

void RenderTicker::dispose() {
    _creator->_removeTicker(shared_from_this());
    Ticker::dispose();
}
} // namespace keels