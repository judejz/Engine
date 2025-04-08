#include "flutter/lib/foundation/stack_frame.h"
#include "flutter/lib/foundation/utils.h"

#include <gtest/gtest.h>

namespace keels {
    TEST(StackFrameTest, Constructor) {
        StackFrame frame(
            0,                      // number
            39,                     // column
            42,                     // line
            "dart",                 // packageScheme
            "core-patch",           // package
            "errors_patch.dart",    // packagePath
            "_AssertionError",      // className
            "_doThrowNew",          // method
            false,                  // isConstructor
            "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)"      // source
        );

        EXPECT_EQ(frame.number, 0);
        EXPECT_EQ(frame.column, 39);
        EXPECT_EQ(frame.line, 42);
        EXPECT_EQ(frame.packageScheme, "dart");
        EXPECT_EQ(frame.package, "core-patch");
        EXPECT_EQ(frame.packagePath, "errors_patch.dart");
        EXPECT_EQ(frame.className, "_AssertionError");
        EXPECT_EQ(frame.method, "_doThrowNew");
        EXPECT_EQ(frame.isConstructor, false);
        EXPECT_EQ(frame.source, "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)");
    }

    TEST(StackFrameTest, HashFunction) {
        StackFrame frame1(
            0,                      // number
            39,                     // column
            42,                     // line
            "dart",                 // packageScheme
            "core-patch",           // package
            "errors_patch.dart",    // packagePath
            "_AssertionError",      // className
            "_doThrowNew",          // method
            false,                  // isConstructor
            "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)"      // source
        );

        StackFrame frame2(
            0,                      // number
            39,                     // column
            42,                     // line
            "dart",                 // packageScheme
            "core-patch",           // package
            "errors_patch.dart",    // packagePath
            "_AssertionError",      // className
            "_doThrowNew",          // method
            false,                  // isConstructor
            "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)"      // source
        );

        StackFrame frame3(
            1,                      // number
            39,                     // column
            42,                     // line
            "dart",                 // packageScheme
            "core-patch",           // package
            "errors_patch.dart",    // packagePath
            "_AssertionError",      // className
            "_doThrowNew",          // method
            false,                  // isConstructor
            "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)"      // source
        );

        EXPECT_EQ(frame1.Hash(), frame2.Hash());  // 相同对象哈希值相同
        EXPECT_NE(frame1.Hash(), frame3.Hash());  // 不同对象哈希值不同
    }

    TEST(StackFrameTest, ToString) {
        StackFrame frame(
            0,                      // number
            39,                     // column
            42,                     // line
            "dart",                 // packageScheme
            "core-patch",           // package
            "errors_patch.dart",    // packagePath
            "_AssertionError",      // className
            "_doThrowNew",          // method
            false,                  // isConstructor
            "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)"      // source
        );

        std::string expected = "StackFrame(#0, dart:core-patch/errors_patch.dart:42:39, className: _AssertionError, method: _doThrowNew)";
        EXPECT_EQ(frame.ToString(), expected);
    }

    const std::string stackString = 
        "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)\n"
        "#1      _AssertionError._throwNew (dart:core-patch/errors_patch.dart:38:5)\n"
        "#2      new Text (package:flutter/src/widgets/text.dart:287:10)\n"
        "#3      _MyHomePageState.build (package:hello_flutter/main.dart:72:16)\n"
        "#4      StatefulElement.build (package:flutter/src/widgets/framework.dart:4414:27)\n"
        "#5      ComponentElement.performRebuild (package:flutter/src/widgets/framework.dart:4303:15)\n"
        "#6      Element.rebuild (package:flutter/src/widgets/framework.dart:4027:5)\n"
        "#7      ComponentElement._firstBuild (package:flutter/src/widgets/framework.dart:4286:5)\n"
        "#8      StatefulElement._firstBuild (package:flutter/src/widgets/framework.dart:4461:11)\n"
        "#9      ComponentElement.mount (package:flutter/src/widgets/framework.dart:4281:5)\n"
        "#10     Element.inflateWidget (package:flutter/src/widgets/framework.dart:3276:14)\n"
        "#11     Element.updateChild (package:flutter/src/widgets/framework.dart)\n"
        "#12     SingleChildRenderObjectElement.mount (package:flutter/blah.dart:999:9)\n"
        "#13     main (package:hello_flutter/main.dart:10:4)";

    const std::vector<StackFrame> stackFrames = {
        StackFrame(0, 39, 42, "dart", "core-patch", "errors_patch.dart", "_AssertionError", "_doThrowNew", false, "#0      _AssertionError._doThrowNew (dart:core-patch/errors_patch.dart:42:39)"),
        StackFrame(1, 5, 38, "dart", "core-patch", "errors_patch.dart", "_AssertionError", "_throwNew", false, "#1      _AssertionError._throwNew (dart:core-patch/errors_patch.dart:38:5)"),
        StackFrame(2, 10, 287, "package", "flutter", "src/widgets/text.dart", "Text", "", false, "#2      new Text (package:flutter/src/widgets/text.dart:287:10)"),
        StackFrame(3, 16, 72, "package", "hello_flutter", "main.dart", "_MyHomePageState", "build", false, "#3      _MyHomePageState.build (package:hello_flutter/main.dart:72:16)"),
        StackFrame(4, 27, 4414, "package", "flutter", "src/widgets/framework.dart", "StatefulElement", "build", false, "#4      StatefulElement.build (package:flutter/src/widgets/framework.dart:4414:27)"),
        StackFrame(5, 15, 4303, "package", "flutter", "src/widgets/framework.dart", "ComponentElement", "performRebuild", false, "#5      ComponentElement.performRebuild (package:flutter/src/widgets/framework.dart:4303:15)"),
        StackFrame(6, 5, 4027, "package", "flutter", "src/widgets/framework.dart", "Element", "rebuild", false, "#6      Element.rebuild (package:flutter/src/widgets/framework.dart:4027:5)"),
        StackFrame(7, 5, 4286, "package", "flutter", "src/widgets/framework.dart", "ComponentElement", "_firstBuild", false, "#7      ComponentElement._firstBuild (package:flutter/src/widgets/framework.dart:4286:5)"),
        StackFrame(8, 11, 4461, "package", "flutter", "src/widgets/framework.dart", "StatefulElement", "_firstBuild", false, "#8      StatefulElement._firstBuild (package:flutter/src/widgets/framework.dart:4461:11)"),
        StackFrame(9, 5, 4281, "package", "flutter", "src/widgets/framework.dart", "ComponentElement", "mount", false, "#9      ComponentElement.mount (package:flutter/src/widgets/framework.dart:4281:5)"),
        StackFrame(10, 14, 3276, "package", "flutter", "src/widgets/framework.dart", "Element", "inflateWidget", false, "#10     Element.inflateWidget (package:flutter/src/widgets/framework.dart:3276:14)"),
        StackFrame(11, -1, -1, "package", "flutter", "src/widgets/framework.dart", "Element", "updateChild", false, "#11     Element.updateChild (package:flutter/src/widgets/framework.dart)"),
        StackFrame(12, 9, 999, "package", "flutter", "blah.dart", "SingleChildRenderObjectElement", "mount", false, "#12     SingleChildRenderObjectElement.mount (package:flutter/blah.dart:999:9)"),
        StackFrame(13, 4, 10, "package", "hello_flutter",  "main.dart", "", "main", false, "#13     main (package:hello_flutter/main.dart:10:4)")
    };

    const std::string stackFrameNoCols = 
        "#0      blah (package:assertions/main.dart:4)\n"
        "#1      main (package:assertions/main.dart:8)\n"
        "#2      _runMainZoned.<anonymous closure>.<anonymous closure> (dart:ui/hooks.dart:239)\n"
        "#3      _rootRun (dart:async/zone.dart:1126)\n"
        "#4      _CustomZone.run (dart:async/zone.dart:1023)\n"
        "#5      _runZoned (dart:async/zone.dart:1518)\n"
        "#6      runZoned (dart:async/zone.dart:1502)\n"
        "#7      _runMainZoned.<anonymous closure> (dart:ui/hooks.dart:231)\n"
        "#8      _startIsolate.<anonymous closure> (dart:isolate-patch/isolate_patch.dart:307)\n"
        "#9      _RawReceivePortImpl._handleMessage (dart:isolate-patch/isolate_patch.dart:174)";

    const std::vector<StackFrame> stackFrameNoColsFrames = {
        StackFrame(0, -1, 4, "package", "assertions", "main.dart", "", "blah", false, "#0      blah (package:assertions/main.dart:4)"),
        StackFrame(1, -1, 8, "package", "assertions", "main.dart", "", "main", false, "#1      main (package:assertions/main.dart:8)"),
        StackFrame(2, -1, 239, "dart", "ui", "hooks.dart", "", "_runMainZoned", false, "#2      _runMainZoned.<anonymous closure>.<anonymous closure> (dart:ui/hooks.dart:239)"),
        StackFrame(3, -1, 1126, "dart", "async", "zone.dart", "", "_rootRun", false, "#3      _rootRun (dart:async/zone.dart:1126)"),
        StackFrame(4, -1, 1023, "dart", "async", "zone.dart", "_CustomZone", "run", false, "#4      _CustomZone.run (dart:async/zone.dart:1023)"),
        StackFrame(5, -1, 1518, "dart", "async", "zone.dart", "", "_runZoned", false, "#5      _runZoned (dart:async/zone.dart:1518)"),
        StackFrame(6, -1, 1502, "dart", "async", "zone.dart", "", "runZoned", false, "#6      runZoned (dart:async/zone.dart:1502)"),
        StackFrame(7, -1, 231, "dart", "ui", "hooks.dart", "", "_runMainZoned", false, "#7      _runMainZoned.<anonymous closure> (dart:ui/hooks.dart:231)"),
        StackFrame(8, -1, 307, "dart", "isolate-patch", "isolate-patch.dart", "", "_startIsolate", false, "#8      _startIsolate.<anonymous closure> (dart:isolate-patch/isolate_patch.dart:307)"),
        StackFrame(9, -1, 174, "dart", "isolate-patch", "isolate-patch.dart", "_RawReceivePortImpl", "_handleMessage", false, "#9      _RawReceivePortImpl._handleMessage (dart:isolate-patch/isolate_patch.dart:174)")
    };

    const std::string webStackTrace = 
        "package:dart-sdk/lib/_internal/js_dev_runtime/private/ddc_runtime/errors.dart 196:49  throw_\n"
        "package:assertions/main.dart 4:3                                                      blah\n"
        "package:assertions/main.dart 8:5                                                      main$\n"
        "package:assertions/main_web_entrypoint.dart 9:3                                       main$\n"
        "package:dart-sdk/lib/_internal/js_dev_runtime/patch/async_patch.dart 47:50            onValue\n"
        "package:dart-sdk/lib/async/zone.dart 1381:54                                          runUnary\n"
        "object_test.dart 210:5                                                                performLayout\n"
        "package:dart-sdk/lib/async/future_impl.dart 140:18                                    handleValue\n"
        "package:dart-sdk/lib/async/future_impl.dart 682:44                                    handleValueCallback\n"
        "package:dart-sdk/lib/async/future_impl.dart 711:32                                    _propagateToListeners\n"
        "package:dart-sdk/lib/async/future_impl.dart 391:9                                     callback\n"
        "package:dart-sdk/lib/async/schedule_microtask.dart 43:11                              _microtaskLoop\n"
        "package:dart-sdk/lib/async/schedule_microtask.dart 52:5                               _startMicrotaskLoop\n"
        "package:dart-sdk/lib/_internal/js_dev_runtime/patch/async_patch.dart 168:15           <fn>";
    
    const std::vector<StackFrame> webStackTraceFrames = {
        StackFrame(-1, 49, 196, "package", "dart-sdk", "lib/_internal/js_dev_runtime/private/ddc_runtime/errors.dart", "<unknown>", "throw_", false, "package:dart-sdk/lib/_internal/js_dev_runtime/private/ddc_runtime/errors.dart 196:49  throw_"),
        StackFrame(-1, 3, 4, "package", "assertions", "main.dart", "<unknown>", "blah", false, "package:assertions/main.dart 4:3                                                      blah"),
        StackFrame(-1, 5, 8, "package", "assertions", "main.dart", "<unknown>", "main$", false, "package:assertions/main.dart 8:5                                                      main$"),
        StackFrame(-1, 3, 9, "package", "assertions", "main_web_entrypoint.dart", "<unknown>", "main$", false, "package:assertions/main_web_entrypoint.dart 9:3                                       main$"),
        StackFrame(-1, 50, 47, "package", "dart-sdk", "lib/_internal/js_dev_runtime/patch/async_patch.dart", "<unknown>", "onValue", false, "package:dart-sdk/lib/_internal/js_dev_runtime/patch/async_patch.dart 47:50            onValue"),
        StackFrame(-1, 54, 1381, "package", "dart-sdk", "lib/async/zone.dart", "<unknown>", "runUnary", false, "package:dart-sdk/lib/async/zone.dart 1381:54                                          runUnary"),
        StackFrame(-1, 5, 210, "<unknown>", "<unknown>", "<unknown>", "<unknown>", "performLayout", false, "object_test.dart 210:5                                                                performLayout"),
        StackFrame(-1, 18, 140, "package", "dart-sdk", "lib/async/future_impl.dart", "<unknown>", "handleValue", false, "package:dart-sdk/lib/async/future_impl.dart 140:18                                    handleValue"),
        StackFrame(-1, 44, 682, "package", "dart-sdk", "lib/async/future_impl.dart", "<unknown>", "handleValueCallback", false, "package:dart-sdk/lib/async/future_impl.dart 682:44                                    handleValueCallback"),
        StackFrame(-1, 32, 711, "package", "dart-sdk", "lib/async/future_impl.dart", "<unknown>", "_propagateToListeners", false, "package:dart-sdk/lib/async/future_impl.dart 711:32                                    _propagateToListeners"),
        StackFrame(-1, 9, 391, "package", "dart-sdk", "lib/async/future_impl.dart", "<unknown>", "callback", false, "package:dart-sdk/lib/async/future_impl.dart 391:9                                     callback"),
        StackFrame(-1, 11, 43, "package", "dart-sdk", "lib/async/schedule_microtask.dart", "<unknown>", "_microtaskLoop", false, "package:dart-sdk/lib/async/schedule_microtask.dart 43:11                              _microtaskLoop"),
        StackFrame(-1, 5, 52, "package", "dart-sdk", "lib/async/schedule_microtask.dart", "<unknown>", "_startMicrotaskLoop", false, "package:dart-sdk/lib/async/schedule_microtask.dart 52:5                               _startMicrotaskLoop"),
        StackFrame(-1, 15, 168, "package", "dart-sdk", "lib/_internal/js_dev_runtime/patch/async_patch.dart", "<unknown>", "<fn>", false, "package:dart-sdk/lib/_internal/js_dev_runtime/patch/async_patch.dart 168:15           <fn>")
    };

    const std::string mangledStackString = 
    "dart:async/future_impl.dart 23:44                              _Completer.completeError\n"
    "test\\bindings_async_gap_test.dart 42:17                        main.<fn>.<fn>\n"
    "package:flutter_test/src/binding.dart 744:19                   TestWidgetsFlutterBinding._runTestBody\n"
    "===== asynchronous gap ===========================\n"
    "dart:async/zone.dart 1121:19                                   _CustomZone.registerUnaryCallback\n"
    "dart:async-patch/async_patch.dart 83:23                        _asyncThenWrapperHelper\n"
    "dart:async/zone.dart 1222:13                                   _rootRunBinary\n"
    "dart:async/zone.dart 1107:19                                   _CustomZone.runBinary\n"
    "package:flutter_test/src/binding.dart 724:14                   TestWidgetsFlutterBinding._runTest\n"
    "package:flutter_test/src/binding.dart 1124:24                  AutomatedTestWidgetsFlutterBinding.runTest.<fn>\n"
    "package:fake_async/fake_async.dart 177:54                      FakeAsync.run.<fn>.<fn>\n"
    "dart:async/zone.dart 1190:13                                   _rootRun\n";

const std::vector<StackFrame> asyncStackFrames = {
    StackFrame(0, 57, 40, "file", "<unknown>", "/path/to/flutter/packages/flutter/test/foundation/error_reporting_test.dart", "", "getSampleStack", false, "#0      getSampleStack.<anonymous closure> (file:///path/to/flutter/packages/flutter/test/foundation/error_reporting_test.dart:40:57)"),
    StackFrame(1, 31, 224, "dart", "async", "future.dart", "Future", "sync", true, "#1      new Future.sync (dart:async/future.dart:224:31)"),
    StackFrame(2, 10, 40, "file", "<unknown>", "/path/to/flutter/packages/flutter/test/foundation/error_reporting_test.dart", "", "getSampleStack", false, "#2      getSampleStack (file:///path/to/flutter/packages/flutter/test/foundation/error_reporting_test.dart:40:10)"),
    StackFrame(3, 40, 46, "file", "<unknown>", "/path/to/flutter/packages/flutter/foundation/error_reporting_test.dart", "", "main", false, "#3      main (file:///path/to/flutter/packages/flutter/test/foundation/error_reporting_test.dart:46:40)"),
    StackFrame(4, 17, 43, "package", "flutter_goldens", "flutter_goldens.dart", "", "main", false, "#4      main (package:flutter_goldens/flutter_goldens.dart:43:17)"),
    StackFrame::asynchronousSuspension,
    StackFrame(5, 18, 47, "file", "<unknown>", "/temp/path.whatever/listener.dart", "", "main", false, "#5      main.<anonymous closure>.<anonymous closure> (file:///temp/path.whatever/listener.dart:47:18)"),
    StackFrame(6, 13, 1126, "dart", "async", "zone.dart", "", "_rootRun", false, "#6      _rootRun (dart:async/zone.dart:1126:13)"),
    StackFrame(7, 19, 1023, "dart", "async", "zone.dart", "_CustomZone", "run", false, "#7      _CustomZone.run (dart:async/zone.dart:1023:19)"),
    StackFrame(8, 10, 1518, "dart", "async", "zone.dart", "", "_runZoned", false, "#8      _runZoned (dart:async/zone.dart:1518:10)"),
    StackFrame(9, 12, 1465, "dart", "async", "zone.dart", "", "runZoned", false, "#9      runZoned (dart:async/zone.dart:1465:12)"),
    StackFrame(10, 22, 130, "package", "test_api", "src/backend/declarer.dart", "Declarer", "declare", false, "#10     Declarer.declare (package:test_api/src/backend/declarer.dart:130:22)"),
    StackFrame(11, 26, 124, "package", "test_api", "src/remote_listener.dart", "RemoteListener", "start", false, "#11     RemoteListener.start.<anonymous closure>.<anonymous closure>.<anonymous closure> (package:test_api/src/remote_listener.dart:124:26)"),
    StackFrame::asynchronousSuspension,
    StackFrame(12, 13, 1126, "dart", "async", "zone.dart", "", "_rootRun", false, "#12     _rootRun (dart:async/zone.dart:1126:13)"),
    StackFrame(13, 19, 1023, "dart", "async", "zone.dart", "_CustomZone", "run", false, "#13     _CustomZone.run (dart:async/zone.dart:1023:19)"),
    StackFrame(14, 10, 1518, "dart", "async", "zone.dart", "", "_runZoned", false, "#14     _runZoned (dart:async/zone.dart:1518:10)"),
    StackFrame(15, 12, 1502, "dart", "async", "zone.dart", "", "runZoned", false, "#15     runZoned (dart:async/zone.dart:1502:12)"),
    StackFrame(16, 9, 70, "package", "test_api", "src/remote_listener.dart", "RemoteListener", "start", false, "#16     RemoteListener.start.<anonymous closure>.<anonymous closure> (package:test_api/src/remote_listener.dart:70:9)"),
    StackFrame(17, 13, 1126, "dart", "async", "zone.dart", "", "_rootRun", false, "#17     _rootRun (dart:async/zone.dart:1126:13)"),
    StackFrame(18, 19, 1023, "dart", "async", "zone.dart", "_CustomZone", "run", false, "#18     _CustomZone.run (dart:async/zone.dart:1023:19)"),
    StackFrame(19, 10, 1518, "dart", "async", "zone.dart", "", "_runZoned", false, "#19     _runZoned (dart:async/zone.dart:1518:10)"),
    StackFrame(20, 12, 1465, "dart", "async", "zone.dart", "", "runZoned", false, "#20     runZoned (dart:async/zone.dart:1465:12)"),
    StackFrame(21, 31, 41, "package", "test_api", "src/backend/stack_trace_formatter.dart", "StackTraceFormatter", "asCurrent", false, "#21     StackTraceFormatter.asCurrent (package:test_api/src/backend/stack_trace_formatter.dart:41:31)"),
    StackFrame(22, 29, 69, "package", "test_api", "src/remote_listener.dart", "RemoteListener", "start", false, "#22     RemoteListener.start.<anonymous closure> (package:test_api/src/remote_listener.dart:69:29)"),
    StackFrame(23, 13, 1126, "dart", "async", "zone.dart", "", "_rootRun", false, "#23     _rootRun (dart:async/zone.dart:1126:13)"),
    StackFrame(24, 19, 1023, "dart", "async", "zone.dart", "_CustomZone", "run", false, "#24     _CustomZone.run (dart:async/zone.dart:1023:19)"),
    StackFrame(25, 10, 1518, "dart", "async", "zone.dart", "", "_runZoned", false, "#25     _runZoned (dart:async/zone.dart:1518:10)"),
    StackFrame(26, 12, 1465, "dart", "async", "zone.dart", "", "runZoned", false, "#26     runZoned (dart:async/zone.dart:1465:12)"),
    StackFrame(27, 31, 34, "package", "test_api", "src/suite_channel_manager.dart", "SuiteChannelManager", "asCurrent", false, "#27     SuiteChannelManager.asCurrent (package:test_api/src/suite_channel_manager.dart:34:31)"),
    StackFrame(28, 27, 68, "package", "test_api", "src/remote_listener.dart", "RemoteListener", "start", false, "#28     RemoteListener.start (package:test_api/src/remote_listener.dart:68:27)"),
    StackFrame(29, 25, 17, "file", "<unknown>", "/temp/path.whatever/listener.dart", "", "serializeSuite", false, "#29     serializeSuite (file:///temp/path.whatever/listener.dart:17:25)"),
    StackFrame(30, 36, 43, "file", "<unknown>", "/temp/path.whatever/listener.dart", "", "main", false, "#30     main (file:///temp/path.whatever/listener.dart:43:36)"),
    StackFrame(31, 25, 239, "dart", "ui", "hooks.dart", "", "_runMainZoned", false, "#31     _runMainZoned.<anonymous closure>.<anonymous closure> (dart:ui/hooks.dart:239:25)"),
    StackFrame(32, 13, 1126, "dart", "async", "zone.dart", "", "_rootRun", false, "#32     _rootRun (dart:async/zone.dart:1126:13)"),
    StackFrame(33, 19, 1023, "dart", "async", "zone.dart", "_CustomZone", "run", false, "#33     _CustomZone.run (dart:async/zone.dart:1023:19)"),
    StackFrame(34, 10, 1518, "dart", "async", "zone.dart", "", "_runZoned", false, "#34     _runZoned (dart:async/zone.dart:1518:10)"),
    StackFrame(35, 12, 1502, "dart", "async", "zone.dart", "", "runZoned", false, "#35     runZoned (dart:async/zone.dart:1502:12)"),
    StackFrame(36, 5, 231, "dart", "ui", "hooks.dart", "", "_runMainZoned", false, "#36     _runMainZoned.<anonymous closure> (dart:ui/hooks.dart:231:5)"),
    StackFrame(37, 19, 307, "dart", "isolate-patch", "isolate_patch.dart", "", "_startIsolate", false, "#37     _startIsolate.<anonymous closure> (dart:isolate-patch/isolate_patch.dart:307:19)"),
    StackFrame(38, 12, 174, "dart", "isolate-patch", "isolate_patch.dart", "_RawReceivePortImpl", "_handleMessage", false, "#38     _RawReceivePortImpl._handleMessage (dart:isolate-patch/isolate_patch.dart:174:12)")
};

    TEST(StackFrameTest, ParsesLine) {
        EXPECT_EQ(
            *StackFrame::fromStackTraceLine(split(stackString, '\n')[0]),
            stackFrames[0]
        );
    }

    TEST(StackFrameTest, ParsesString) {
        size_t idx = 0;
        for (const auto& frame : StackFrame::fromStackString(stackString)) {
            EXPECT_EQ(*frame, stackFrames[idx]);
            idx++;
        }  
    }

    TEST(StackFrameTest, ParsesStackTrace) {
        size_t idx = 0;
        for (const auto& frame : StackFrame::fromStackTrace(StringStackTrace::fromString(stackString))) {
            EXPECT_EQ(*frame, stackFrames[idx]);
            idx++;
        }
    }

    TEST(StackFrameTest, ParsesStackWithoutCols) {
        size_t idx = 0;
        for (const auto& frame : StackFrame::fromStackString(stackFrameNoCols)) {
            EXPECT_EQ(*frame, stackFrameNoColsFrames[idx]);
            idx++;
        }
    }

    TEST(StackFrameTest, ParsesWebStack) {
        size_t idx = 0;
        for (const auto& frame : StackFrame::fromStackString(webStackTrace)) {
            EXPECT_EQ(*frame, webStackTraceFrames[idx]);
            idx++;
        }
    }

    TEST(StackFrameTest, ParsesStackOverFlowElision) {
        EXPECT_EQ(*StackFrame::fromStackTraceLine("..."), StackFrame::stackOverFlowElision);
    }

    TEST(StackFrameTest, LiveHandlingOfStackOverflows) {
        // TODO throw StackOverflowError
    }

    TEST(StackFrameTest, TracesFromPackageStackTraceThrowAssertion) {
        EXPECT_DEATH(
            StackFrame::fromStackString(mangledStackString), 
            ".*Got a stack frame from package:stack_trace.*"
        );
    }

    TEST(StackFrameTest, CanParseWebConstructorInvocationWithUnknownClassName) {
        const std::string stackTraceLine = "#32     new (http://localhost:42191/dart-sdk/lib/async/stream_controller.dart:880:9)";
        EXPECT_EQ(
            *StackFrame::fromStackTraceLine(stackTraceLine),
            StackFrame(
                32, 
                9, 
                880,
                "http",
                "<unknown>",
                "dart-sdk/lib/async/stream_controller.dart",
                "<unknown>",
                "",
                false,
                stackTraceLine
            )
        );
    }

    TEST(StackFrameTest, ParsesToNullForWrongFormat) {
        EXPECT_FALSE(StackFrame::fromStackTraceLine("wrong stack trace format"));
    }
}