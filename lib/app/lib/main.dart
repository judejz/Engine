// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

import 'package:flutter/rendering.dart';
import 'package:flutter/material.dart';
import 'package:ffi/ffi.dart';
import 'package:flutter/foundation.dart';
import 'package:flutter/widgets.dart';
import 'src/components/root_box.dart';
import 'src/components/text.dart';
import 'src/components/divider.dart';
import 'src/components/column.dart';
import 'src/components/row.dart';
import 'src/components/if_else.dart';
import 'src/components/image.dart';
import 'src/components/button.dart';
import 'src/components/lazy_for_each.dart';
import 'dart:ffi';
// import 'src/helpers/semantics.dart';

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

  // Create the root RenderObject with a white background and a positioned child
  RenderBox rootRenderObject = RenderDecoratedBox(
      decoration: const BoxDecoration(color: Color(0xFFFFFFFF)),
      child: RenderPositionedBox(
        child: objLists[0][0] as RenderBox,
      ));

  // Create the first RenderView with the root RenderObject
  RenderView firstView = RenderView(
      view: RendererBinding.instance.platformDispatcher.implicitView!,
      child: rootRenderObject);

  // Add the first RenderView to the RenderingFlutterBinding
  (root! as RenderingFlutterBinding).addRenderView(firstView);

  // Get the default RenderView (the first view in the list)
  final defaultRenderView =
      (root! as RenderingFlutterBinding).renderViews.first;

  // Attach the default RenderView to the root PipelineOwner
  defaultRenderView
      .attach((root! as RenderingFlutterBinding).rootPipelineOwner);

  // Prepare the initial frame for rendering
  defaultRenderView.prepareInitialFrame();

  // Schedule a frame to render the UI
  (root! as RenderingFlutterBinding).scheduleFrame();

  // Clear the first list of objects after setup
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
      nativeApi.lookupFunction<RegistCreateRootCall, CppRegCreateRootCall>(
          "registerCreateRoot");
  print("regist dart createRoot");
  regCreateRoot(Pointer.fromFunction(createRoot));

  TextRegister textRegister = TextRegister(nativeApi);
  textRegister.init();

  DividerRegister dividerRegister = DividerRegister(nativeApi);
  dividerRegister.init();

  ColumnRegister columnRegister = ColumnRegister(nativeApi);
  columnRegister.init();

  IfElseRegister ifElseRegister = IfElseRegister(nativeApi);
  ifElseRegister.init();

  RowRegister rowRegister = RowRegister(nativeApi);
  rowRegister.init();

  ImageRegister imageRegister = ImageRegister(nativeApi);
  imageRegister.init();

  // ButtonRegister buttonRegister = ButtonRegister(nativeApi);
  // buttonRegister.init();

  LazyForEachRegister lazyForEachRegister = LazyForEachRegister(nativeApi);
  lazyForEachRegister.init();

  CppInitCall initCall =
      nativeApi.lookupFunction<InitCall, CppInitCall>("init_and_load");
  print("init CJ");
  initCall();

  // provide instance for binding
  root = RenderingFlutterBinding.ensureInitialized();

  // formating app from FrameNode tree, done by Cangjie runtime
  CppStartCall startCall =
      nativeApi.lookupFunction<StartCall, CppStartCall>("startup");
  print("start CJ");
  startCall();
  print("end CJ");

  // // provide instance for binding
  // root = RenderingFlutterBinding.ensureInitialized();

  // RenderBox child = createLazyForEachRenderObject(0);
  // RenderFlex flex = RenderFlex(
  //   direction: Axis.vertical,
  //   textDirection: TextDirection.ltr,
  //   mainAxisAlignment: MainAxisAlignment.center,
  // );
  // if (child is RenderScrollSemantics) {
  //     flex.setupParentData(child);
  //     final FlexParentData parentData = child.parentData as FlexParentData;
  //     parentData.flex = 1;
  // }
  // List<RenderBox> subComponentList = [child];
  // flex.addAll(subComponentList);
  // // Create the root RenderObject with a white background and a positioned child
  // RenderBox rootRenderObject = RenderDecoratedBox(
  //     decoration: const BoxDecoration(color: Color(0xFFFFFFFF)),
  //     child: RenderPositionedBox(
  //       child:
  //         RenderConstrainedBox(
  //           additionalConstraints: BoxConstraints.tightFor(
  //               width: 100, height: 100),
  //           child: RenderDecoratedBox(
  //               decoration: BoxDecoration(color: Color(0xFFFF0000)),
  //               child: flex,
  //           )
  //         )
  //     ));

  // // Create the first RenderView with the root RenderObject
  // RenderView firstView = RenderView(
  //     view: RendererBinding.instance.platformDispatcher.implicitView!,
  //     child: rootRenderObject);

  // // Add the first RenderView to the RenderingFlutterBinding
  // (root! as RenderingFlutterBinding).addRenderView(firstView);

  // // Get the default RenderView (the first view in the list)
  // final defaultRenderView =
  //     (root! as RenderingFlutterBinding).renderViews.first;

  // // Attach the default RenderView to the root PipelineOwner
  // defaultRenderView
  //     .attach((root! as RenderingFlutterBinding).rootPipelineOwner);

  // // Prepare the initial frame for rendering
  // defaultRenderView.prepareInitialFrame();

  // // Schedule a frame to render the UI
  // (root! as RenderingFlutterBinding).scheduleFrame();

  // // Clear the first list of objects after setup
  // objLists[0].clear();
}
