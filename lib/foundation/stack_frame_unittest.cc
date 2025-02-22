#include "stack_frame.h"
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
}