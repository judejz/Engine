// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

import 'package:flutter/rendering.dart';
import 'package:flutter/material.dart';
import 'package:ffi/ffi.dart';
import 'package:flutter/foundation.dart';

import 'binding.dart';
import 'dart:ffi';

final class TextAttributes extends Struct {
  @Int32()
  external int framenodeId;
  external Pointer<Utf8> textStr;
  @Double()
  external double fontSize;
  @Uint32()
  external int fontColor;
}

final class ColumnAttributes extends Struct {
  @Int32()
  external int framenodeId;
  @Double()
  external double width;
  @Double()
  external double height;
  @Uint32()
  external int backgroundColor;
}

typedef InitCall = Void Function();
typedef CppInitCall = void Function();

typedef StartCall = Void Function();
typedef CppStartCall = void Function();

typedef RegCreateRootCall = Void Function();
typedef RegistCreateRootCall = Void Function(
    Pointer<NativeFunction<RegCreateRootCall>>
);
typedef CppRegCreateRootCall = void Function(
    Pointer<NativeFunction<RegCreateRootCall>>
);

typedef RegCreateColumnCall = Void Function(ColumnAttributes);
typedef RegistCreateColumnCall = Void Function(
    Pointer<NativeFunction<RegCreateColumnCall>>
);
typedef CppRegCreateColumnCall = void Function(
    Pointer<NativeFunction<RegCreateColumnCall>>
);

typedef RegCreateTextCall = Void Function(TextAttributes);
typedef RegistCreateTextCall = Void Function(
    Pointer<NativeFunction<RegCreateTextCall>>
);
typedef CppRegCreateTextCall = void Function(
    Pointer<NativeFunction<RegCreateTextCall>>
);

typedef SetDepthCall = Void Function(Int32 depth);
typedef RegSetDepth = Void Function(Pointer<NativeFunction<SetDepthCall>>);
typedef CppRegSetDepth = void Function(Pointer<NativeFunction<SetDepthCall>>);

List<List<RenderObject>> objLists = [[]];

BindingBase? root = null;

int curDepth = 0;
int lastDepth = 0;

void setDepth(int depth) {
  for (int index = objLists.length; index <= depth; index++) {
    objLists.add([]);
  }
  lastDepth = curDepth;
  curDepth = depth;
}

void createText(TextAttributes textAttributes) {
  print("dart createText");
  final textString = textAttributes.textStr.toDartString();
  final textFontsize = textAttributes.fontSize;
  final textFontcolor = textAttributes.fontColor;
  Color textColor = Color(textFontcolor);
  objLists[curDepth].add(RenderParagraph(
    TextSpan(
      text: textString,
      style: TextStyle(fontSize: textFontsize, color: textColor,),
    ),
    textDirection: TextDirection.ltr,
    ));
}

void createColumn(ColumnAttributes columnAttributes) {
  print("dart createColumn");
  List<RenderBox> subComponentList = [];
  RenderBox? subComponent = null;
  for (RenderObject obj in objLists[lastDepth]) {
    subComponent = obj as RenderBox;
    subComponentList.add(subComponent);
  }
  final columnWidth = columnAttributes.width;
  final columnHeight = columnAttributes.height;
  final backgroundColor = columnAttributes.backgroundColor;
  Color columnBackgroundcolor = Color(backgroundColor);
  objLists[curDepth].add(
    RenderConstrainedBox(
      additionalConstraints: BoxConstraints.tightFor(width: columnWidth, height: columnHeight),
      child: RenderDecoratedBox(
        decoration: BoxDecoration(color: columnBackgroundcolor),
        child: RenderFlex(
          direction: Axis.vertical,
          textDirection: TextDirection.ltr,
          mainAxisAlignment: MainAxisAlignment.center,
          children: subComponentList,
        )
      )
    )
  );
}

void createRoot() {
  print("dart createRoot");
  // We use ViewRenderingFlutterBinding to attach the render tree to the window.
  root = ViewRenderingFlutterBinding(
    // The root of our render tree is a RenderPositionedBox, which centers its
    // child both vertically and horizontally.
    root: RenderPositionedBox(
      // We use a RenderParagraph to display the text 'Hello, world.' without
      // any explicit styling.
      child: objLists[0][0] as RenderBox,
    ),
  );
  objLists[0].clear();
}


void main() {
  DynamicLibrary nativeApi = DynamicLibrary.open("libflutter_glue.so");

  print("found glue so file");
  CppRegSetDepth regSetDepth = 
      nativeApi.lookupFunction<RegSetDepth, CppRegSetDepth>("registerSetDepth");
  regSetDepth(Pointer.fromFunction(setDepth));

  CppRegCreateTextCall regCreateText = 
      nativeApi.lookupFunction<RegistCreateTextCall, CppRegCreateTextCall>("registerCreateText");
  print("regist dart createText");
  regCreateText(Pointer.fromFunction(createText));

  CppRegCreateRootCall regCreateRoot = 
      nativeApi.lookupFunction<RegistCreateRootCall, CppRegCreateRootCall>("registerCreateRoot");
  print("regist dart createRoot");
  regCreateRoot(Pointer.fromFunction(createRoot));

  CppRegCreateColumnCall regCreateColumn = 
      nativeApi.lookupFunction<RegistCreateColumnCall, CppRegCreateColumnCall>("registerCreateColumn");
  print("regist dart createColumn");
  regCreateColumn(Pointer.fromFunction(createColumn));

  CppInitCall initCall =
      nativeApi.lookupFunction<InitCall, CppInitCall>("init_and_load");
  print("init CJ");
  initCall();

  CppStartCall startCall =
      nativeApi.lookupFunction<StartCall, CppStartCall>("startup");
  print("start CJ");
  startCall();
  print("end CJ");
}
