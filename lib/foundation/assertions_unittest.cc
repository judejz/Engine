#include "flutter/lib/foundation/assertions.h"
#include "flutter/lib/foundation/capture_output.h"
#include "flutter/lib/foundation/utils.h"

#include <gtest/gtest.h>
#include <memory>
#include <string>

using namespace keels;


TEST(AssertionsTest, DebugPrintStack) {
    OutputCapturer oc;
    auto stack = StackTrace::fromString(
        std::string(
            "#0      debugPrintStack (file:///assertions_test.dart:14:77)\n"
        )
    );
    debugPrintStack<std::string>(stack, "Example label", 7);
    EXPECT_EQ(oc.getLines()[0], "Example label");
    EXPECT_TRUE(oc.getLines()[1].find("debugPrintStack") != std::string::npos);
}

TEST(AssertionsTest, ShouldShowMessageOfErrorDescription) {
    std::string descriptionMessage = "This is the message";
    auto errorDescription = std::make_shared<ErrorDescription<std::string>>(descriptionMessage);
    EXPECT_EQ(errorDescription->toString(), descriptionMessage);
}

TEST(AssertionsTest, DebugPrintStack2) {
    OutputCapturer oc;
    auto stack = StackTrace::fromString("#0      debugPrintStack (file:///captureOutput.dart:14:77)\n");
    auto informationCollector = InformationCollector([]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
        return std::vector<std::shared_ptr<DiagnosticsNode>> {
            std::make_shared<ErrorDescription<std::string>>("Example information"),
        };
    });
    auto details = std::make_shared<FlutterErrorDetails<std::string>>(
        "Example exception",
        stack,
        "Example library",
        std::make_shared<ErrorDescription<std::string>>("Example context"),
        std::nullopt,
        informationCollector
    );
    FlutterError<std::string>::dumpErrorToConsole(details);
    EXPECT_TRUE(oc.getLines()[0].find("EXAMPLE LIBRARY") != std::string::npos);
    // TODO support exception to string
    // EXPECT_TRUE(oc.getLines()[1].find("Example context") != std::string::npos);
    EXPECT_TRUE(oc.getLines()[2].find("Example exception") != std::string::npos);

    std::string joined = join(oc.getLines(), "\n");
    EXPECT_TRUE(joined.find("captureOutput") != std::string::npos);
    EXPECT_TRUE(joined.find("\nExample information\n") != std::string::npos);
}

// TODO support exception to string
TEST(AssertionsTest, FlutterErrorDetailsToString) {
    {
        // auto stack = StackTrace::fromString("#0      debugPrintStack (file:///assertions_test.dart:14:77)\n");
        auto informationCollector = InformationCollector([]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
            return std::vector<std::shared_ptr<DiagnosticsNode>> {
                std::make_shared<ErrorDescription<std::string>>("INFO"),
            };
        });        
        auto details = std::make_shared<FlutterErrorDetails<std::string>>(
            "MESSAGE",
            nullptr,
            "LIBRARY",
            std::make_shared<ErrorDescription<std::string>>("CONTEXTING"),
            std::nullopt,
            informationCollector
        );

        std::string EXPECT_EQ = 
            "══╡ EXCEPTION CAUGHT BY LIBRARY ╞════════════════════════════════\n"
            "\n"
            // "The following message was thrown CONTEXTING:\n"
            "MESSAGE\n"
            "\n"
            "INFO\n"
            "═════════════════════════════════════════════════════════════════\n";
        EXPECT_EQ(details->toString(), EXPECT_EQ);
    }
    {
        auto informationCollector = InformationCollector([]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
            return std::vector<std::shared_ptr<DiagnosticsNode>> {
                std::make_shared<ErrorDescription<std::string>>("INFO"),
            };
        });        
        auto details = std::make_shared<FlutterErrorDetails<std::string>>(
            "MESSAGE",
            nullptr,
            "Flutter framework",
            std::make_shared<ErrorDescription<std::string>>("CONTEXTING"),
            std::nullopt,
            informationCollector
        );
        std::string EXPECT_EQ = 
            "══╡ EXCEPTION CAUGHT BY FLUTTER FRAMEWORK ╞══════════════════════\n"
            "\n"
            // "The following message was thrown CONTEXTING:\n"
            "MESSAGE\n"
            "\n"
            "INFO\n"
            "═════════════════════════════════════════════════════════════════\n";

        EXPECT_EQ(details->toString(), EXPECT_EQ); 
    }
    {
        auto informationCollector = InformationCollector([]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
            return std::vector<std::shared_ptr<DiagnosticsNode>> {
                std::make_shared<ErrorDescription<std::string>>("INFO"),
            };
        });        
        auto details = std::make_shared<FlutterErrorDetails<std::string>>(
            "MESSAGE",
            nullptr,
            "Flutter framework",
            std::make_shared<ErrorDescription<std::string>>("CONTEXTING SomeContext(BlaBla)"),
            std::nullopt,
            informationCollector
        );
        std::string EXPECT_EQ = 
            "══╡ EXCEPTION CAUGHT BY FLUTTER FRAMEWORK ╞══════════════════════\n"
            // "The following message was thrown CONTEXTING SomeContext(BlaBla):\n"
            "\n"
            "MESSAGE\n"
            "\n"
            "INFO\n"
            "═════════════════════════════════════════════════════════════════\n";

        EXPECT_EQ(details->toString(), EXPECT_EQ); 
    }
    {
        auto informationCollector = InformationCollector([]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
            return std::vector<std::shared_ptr<DiagnosticsNode>> {
                std::make_shared<ErrorDescription<std::string>>("INFO"),
            };
        });        
        auto details = std::make_shared<FlutterErrorDetails<std::string>>(
            "MESSAGE"
        );
        std::string EXPECT_EQ = 
            "══╡ EXCEPTION CAUGHT BY FLUTTER FRAMEWORK ╞══════════════════════\n"
            // "The following message was thrown:\n"
            "\n"
            "MESSAGE\n"
            "═════════════════════════════════════════════════════════════════\n";
        EXPECT_EQ(details->toString(), EXPECT_EQ); 
    }
}

TEST(AssertionsTest, FlutterErrorDetailsToStringShort) {
    auto informationCollector = InformationCollector([]()->std::vector<std::shared_ptr<DiagnosticsNode>> {
        return std::vector<std::shared_ptr<DiagnosticsNode>> {
            std::make_shared<ErrorDescription<std::string>>("INFO"),
        };
    }); 

    auto details = std::make_shared<FlutterErrorDetails<std::string>>(
        "MESSAGE",
        nullptr,
        "library",
        std::make_shared<ErrorDescription<std::string>>("CONTEXTING"),
        std::nullopt,
        informationCollector
    );

    EXPECT_EQ(details->toStringShort(), "Exception caught by library"); 
}

TEST(AssertionsTest, FlutterErrorDefaultConstructor) {
    auto error = std::make_shared<FlutterError<std::string>>(
        std::string(
             "My Error Summary.\n"
             "My first description.\n"
             "My second description."
        )
    );

    EXPECT_EQ(error->diagnostics.size(), static_cast<size_t>(3));
    EXPECT_EQ(error->diagnostics[0]->getLevel(), DiagnosticLevel::SUMMARY);
    EXPECT_EQ(error->diagnostics[1]->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(error->diagnostics[2]->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(error->diagnostics[0]->toString(), "My Error Summary.");
    EXPECT_EQ(error->diagnostics[1]->toString(), "My first description.");
    EXPECT_EQ(error->diagnostics[2]->toString(), "My second description.");
    // FIXME
    // EXPECT_EQ(
    //   error->toStringDeep(),
    //   std::string(
    //     "FlutterError\n "
    //     "   My Error Summary.\n "
    //     "   My first description.\n "
    //     "   My second description.\n "
    //   )
    // );

    error = std::make_shared<FlutterError<std::string>>(
        std::string(
            "My Error Summary.\n"
            "My first description.\n"
            "My second description.\n"
            "\n"
        )
    );
    EXPECT_EQ(error->diagnostics.size(), static_cast<size_t>(5));
    EXPECT_EQ(error->diagnostics[0]->getLevel(), DiagnosticLevel::SUMMARY);
    EXPECT_EQ(error->diagnostics[1]->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(error->diagnostics[2]->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(error->diagnostics[0]->toString(), "My Error Summary.");
    EXPECT_EQ(error->diagnostics[1]->toString(), "My first description.");
    EXPECT_EQ(error->diagnostics[2]->toString(), "My second description.");
    EXPECT_EQ(error->diagnostics[3]->toString(), "");
    EXPECT_EQ(error->diagnostics[4]->toString(), "");
    // FIXME
    // EXPECT_EQ(
    //   error.toStringDeep(),
    //    "FlutterError\n "
    //    "   My Error Summary.\n "
    //    "   My first description.\n "
    //    "   My second description.\n "
    //    "\n "
    //    "\n ",
    // );

    error = std::make_shared<FlutterError<std::string>>(
        std::string(
            "My Error Summary.\n"
            "My first description.\n"
            "\n"
            "My second description."
        )
    );
    EXPECT_EQ(error->diagnostics.size(), static_cast<size_t>(4));
    EXPECT_EQ(error->diagnostics[0]->getLevel(), DiagnosticLevel::SUMMARY);
    EXPECT_EQ(error->diagnostics[1]->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(error->diagnostics[2]->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(error->diagnostics[3]->getLevel(), DiagnosticLevel::INFO);
    EXPECT_EQ(error->diagnostics[0]->toString(), "My Error Summary.");
    EXPECT_EQ(error->diagnostics[1]->toString(), "My first description.");
    EXPECT_EQ(error->diagnostics[2]->toString(), "");
    EXPECT_EQ(error->diagnostics[3]->toString(), "My second description.");
    // FIXME
    // EXPECT_EQ(
    //   error.toStringDeep(),
    //    "FlutterError\n "
    //    "   My Error Summary.\n "
    //    "   My first description.\n "
    //    "\n "
    //    "   My second description.\n ",
    // );

    error = std::make_shared<FlutterError<std::string>>("My Error Summary.");
    EXPECT_EQ(error->diagnostics.size(), static_cast<size_t>(1));
    EXPECT_EQ(error->diagnostics[0]->getLevel(), DiagnosticLevel::SUMMARY);
    EXPECT_EQ(error->diagnostics[0]->toString(),  "My Error Summary.");
    // FIXME
    // EXPECT_EQ(
    //   error->toStringDeep(),
    //   std::string(
    //     "FlutterError\n   My Error Summary.\n"
    //   )
    // );
}