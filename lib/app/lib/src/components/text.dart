import 'package:flutter/rendering.dart';
import 'package:ffi/ffi.dart';
import 'dart:ffi';

import 'root_box.dart';

final class TextAttributes extends Struct {
  @Int32()
  external int framenodeId;
  external Pointer<Utf8> textStr;
  @Double()
  external double fontSize;
  @Uint32()
  external int fontColor;
}

// final class ColumnAttributes extends Struct {
//   @Int32()
//   external int framenodeId;
//   @Double()
//   external double width;
//   @Double()
//   external double height;
//   @Uint32()
//   external int backgroundColor;
// }

typedef RegCreateTextCall = Void Function(TextAttributes);
typedef RegistCreateTextCall = Void Function(
    Pointer<NativeFunction<RegCreateTextCall>>);
typedef CppRegCreateTextCall = void Function(
    Pointer<NativeFunction<RegCreateTextCall>>);

void createText(TextAttributes textAttributes) {
  final textString = textAttributes.textStr.toDartString();
  final textFontSize = textAttributes.fontSize;
  final textFontColor = textAttributes.fontColor;
  Color textColor = Color(textFontColor);
  objLists[curDepth].add(RenderParagraph(
    TextSpan(
      text: textString,
      style: TextStyle(
        fontSize: textFontSize,
        color: textColor,
      ),
    ),
    textDirection: TextDirection.ltr,
  ));
}

class TextRegister {
  TextRegister(this.nativeApi) {}
  final DynamicLibrary nativeApi;
  void init() {
    CppRegCreateTextCall regCreateTextCall =
        nativeApi.lookupFunction<RegistCreateTextCall, CppRegCreateTextCall>(
            "registerCreateText");
    regCreateTextCall(Pointer.fromFunction(createText));
  }
}
