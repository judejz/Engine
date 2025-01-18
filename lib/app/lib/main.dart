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
import 'src/components/image.dart';
import 'src/helpers/image_create.dart';

import 'binding.dart';
import 'dart:ffi';

typedef InitCall = Void Function();
typedef CppInitCall = void Function();

typedef StartCall = Void Function();
typedef CppStartCall = void Function();

typedef RegCreateRootCall = Void Function();
typedef RegistCreateRootCall = Void Function(
    Pointer<NativeFunction<RegCreateRootCall>>);
typedef CppRegCreateRootCall = void Function(
    Pointer<NativeFunction<RegCreateRootCall>>);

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
  RenderBox rootRenderObject = RenderPositionedBox(
    child: objLists[0][0] as RenderBox,
  );
  RenderView firstView = RenderView(
      view: RendererBinding.instance.platformDispatcher.implicitView!,
      child: rootRenderObject);
  // firstView.prepareInitialFrame();
  // 获取默认的 RenderView（第一个视图）
  (root! as RenderingFlutterBinding).addRenderView(firstView);
  final defaultRenderView =
      (root! as RenderingFlutterBinding).renderViews.first;
  defaultRenderView
      .attach((root! as RenderingFlutterBinding).rootPipelineOwner);
  defaultRenderView.prepareInitialFrame();

  (root! as RenderingFlutterBinding).scheduleFrame();
  objLists[0].clear();
}

void main() {
  print("dart main start");
  DynamicLibrary nativeApi = DynamicLibrary.open("libflutter_glue.so");

  print("found glue so file");
  CppRegSetDepth regSetDepth =
      nativeApi.lookupFunction<RegSetDepth, CppRegSetDepth>("registerSetDepth");
  regSetDepth(Pointer.fromFunction(setDepth));

  // Initialize RenderingFlutterBinding
  root = RenderingFlutterBinding.ensureInitialized();

  CppRegCreateRootCall regCreateRoot =
      nativeApi.lookupFunction<RegistCreateRootCall, CppRegCreateRootCall>(
          "registerCreateRoot");
  print("regist dart createRoot");
  regCreateRoot(Pointer.fromFunction(createRoot));

  TextRegister textRegister = TextRegister(nativeApi);
  textRegister.init();

  ColumnRegister columnRegister = ColumnRegister(nativeApi);
  columnRegister.init();

  RowRegister rowRegister = RowRegister(nativeApi);
  rowRegister.init();

  // [TODO] uncomment this line:
  ImageRegister imageRegister = ImageRegister(nativeApi);
  imageRegister.init();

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
