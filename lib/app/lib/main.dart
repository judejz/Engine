// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

import 'package:flutter/rendering.dart';
import 'package:flutter/material.dart';
import 'package:ffi/ffi.dart';
import 'package:flutter/foundation.dart';

import 'src/components/root_box.dart';
import 'src/components/text.dart';
import 'src/components/column.dart';
import 'src/components/row.dart';
// [TODO] uncomment this line:
// import 'src/components/image.dart';

import 'binding.dart';
import 'dart:ffi';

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

typedef SetDepthCall = Void Function(Int32 depth);
typedef RegSetDepth = Void Function(Pointer<NativeFunction<SetDepthCall>>);
typedef CppRegSetDepth = void Function(Pointer<NativeFunction<SetDepthCall>>);

void setDepth(int depth) {
  for (int index = objLists.length; index <= depth; index++) {
    objLists.add([]);
  }
  lastDepth = curDepth;
  curDepth = depth;
}

void createRoot() {
  print("dart createRoot");
  // We use ViewRenderingFlutterBinding to attach the render tree to the window.
  root = ViewRenderingFlutterBinding(
    // The root of our render tree is a RenderPositionedBox, which centers its
    // child both vertically and horizontally.
    root: RenderPositionedBox(
      child: objLists[0][0] as RenderBox,
    ),
  );
  objLists[0].clear();
}


void main() {
  print("dart main start");
  DynamicLibrary nativeApi = DynamicLibrary.open("libflutter_glue.so");

  print("found glue so file");
  CppRegSetDepth regSetDepth = 
      nativeApi.lookupFunction<RegSetDepth, CppRegSetDepth>("registerSetDepth");
  regSetDepth(Pointer.fromFunction(setDepth));

  CppRegCreateRootCall regCreateRoot = 
      nativeApi.lookupFunction<RegistCreateRootCall, CppRegCreateRootCall>("registerCreateRoot");
  print("regist dart createRoot");
  regCreateRoot(Pointer.fromFunction(createRoot));

  TextRegister textRegister = TextRegister(nativeApi);
  textRegister.init();

  ColumnRegister columnRegister = ColumnRegister(nativeApi);
  columnRegister.init();

  RowRegister rowRegister = RowRegister(nativeApi);
  rowRegister.init();

  // [TODO] uncomment this line:
  // ImageRegister imageRegister = ImageRegister(nativeApi);
  // imageRegister.init();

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
