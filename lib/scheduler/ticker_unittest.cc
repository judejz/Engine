#include <gtest/gtest.h>
#include "ticker.h"

// TEST(TickerCanceledTest, testcase0) {
//   keels::Ticker ticker([](std::chrono::milliseconds elapsed) {
//     std::cout << "Tick: " << elapsed.count() << "ms" << std::endl;
//   }, "Test Ticker");

//   ticker.Start();
//   std::this_thread::sleep_for(std::chrono::seconds(1));
//   ticker.Stop();

//   ticker.future_->GetFuture().wait();
//   std::cout << "Ticker completed." << std::endl;
// }
