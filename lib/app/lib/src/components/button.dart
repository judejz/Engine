import 'package:flutter/rendering.dart';
import 'package:flutter/material.dart';
import 'package:ffi/ffi.dart';
import 'dart:ffi';
import '../helpers/semantics.dart';
import '../helpers/gestures.dart';
import 'root_box.dart';

// support text button only for now
final class ButtonAttributes extends Struct {
  @Int32()
  external int nodeId;
  external Pointer<Utf8> textStr;
}

typedef RegCreateButtonCall = Void Function(ButtonAttributes);
typedef RegistCreateButtonCall = Void Function(
    Pointer<NativeFunction<RegCreateButtonCall>>);
typedef CppRegCreateButtonCall = void Function(
    Pointer<NativeFunction<RegCreateButtonCall>>);
typedef OnTapFuncType = Void Function(Int32 nodeId);
typedef DartOnTapFuncType = void Function(int nodeId);
typedef RerenderFuncType = Void Function();
typedef DartRerenderFuncType = void Function();

// register button creater to c++
class ButtonRegister {
  ButtonRegister(nativeApi) {
    buttonNativeApi = nativeApi;
  }

  static DynamicLibrary? buttonNativeApi = null;
  static DartOnTapFuncType? buttonOnClickCall = null;

  void init() {
    try {
      CppRegCreateButtonCall regCreateButtonCall = buttonNativeApi!
          .lookupFunction<RegistCreateButtonCall, CppRegCreateButtonCall>("registerCreateButton");
      regCreateButtonCall(Pointer.fromFunction(createButton));
    } catch (e, s) {
      print('catch exception when try to create Button: $e');
      print('stack indo: $s');
    }
    try {
      buttonOnClickCall = buttonNativeApi!
          .lookupFunction<OnTapFuncType, DartOnTapFuncType>("buttonOnClick");
    } catch (e) {
      print('catch exception when try to get buttonOnClick func: $e');
    }
  }

  // Helper function for button onClick caller to c++
  static void onTap(int nodeId) {
    print('onTap');
    buttonOnClickCall!(nodeId);
    // [FIXME] rerender should be called when vsync arrives
    DartRerenderFuncType rerenderFunc = buttonNativeApi!.lookupFunction<RerenderFuncType, DartRerenderFuncType>("rerender");
    rerenderFunc();
  }
}

Map<int, void Function()> onTapFuncMap = {};

// Create a Button column
void createButton(ButtonAttributes buttonAttributes) {
  ButtonCreater buttonCreater = ButtonCreater();
  print("dart createButton");
  print("curDepth: $curDepth");
  print("lastDepth: $lastDepth");
  final textString = buttonAttributes.textStr.toDartString();
  final text = (RenderParagraph(
    TextSpan(
      text: textString,
      // TODO: add test style setting for button
      style: TextStyle(
        fontSize: 20,
        color: Colors.black,
      ),
    ),
    textDirection: TextDirection.ltr,
  ));
  void onTapFunc() {
    ButtonRegister.onTap(buttonAttributes.nodeId);
  }

  onTapFuncMap[buttonAttributes.nodeId] = onTapFunc;
  objLists[curDepth].add(
      buttonCreater.createButton(text, onTapFuncMap[buttonAttributes.nodeId]!));
}

// Helper class for creating a button
// Only text button is supported for now, text is the subnode provided
// onTap is the button click callback
class ButtonCreater {
  RenderBox createButton(RenderBox text, void Function() onTap) {
    assert(onTap != nullptr);
    // manager classes for button behavior
    ButtonGestureManager buttonGestureManager =
        ButtonGestureManager(onTap: onTap);
    buttonGestureManager.init();
    SemanticsGestureDelegate semantics =
        DefaultSemanticsGestureDelegate(buttonGestureManager.gestures);
    RenderRawGestureDetector gestureDetector = RenderRawGestureDetector(
        content: text,
        semantics: semantics,
        gestures: buttonGestureManager.gestures);
    gestureDetector.init();

    RenderPointerListener pointerListener = RenderPointerListener(
        onPointerDown: gestureDetector.handlePointerDown, child: text);

    RenderSemanticsGestureHandler gestureHandler =
        RenderSemanticsGestureHandler(
            onTap: onTap,
            behavior: HitTestBehavior.opaque,
            child: pointerListener);

    // regist to semantic tree
    semantics.assignSemantics(gestureHandler);

    return gestureHandler;
  }
}
