import 'package:flutter/rendering.dart';
import 'package:flutter/gestures.dart';
import 'package:flutter/widgets.dart';
import 'package:flutter/material.dart';

import 'dart:ffi';

import 'root_box.dart';
import '../helpers/scroll_manager.dart';
import '../helpers/semantics.dart';
import '../helpers/scroll_manager.dart';
import '../helpers/gestures.dart';

final class LazyForEachAttributes extends Struct {
  @Int32()
  external int framenodeId;
}

typedef RegCreateLazyForEachCall = Void Function(LazyForEachAttributes);
typedef RegistCreateLazyForEachCall = Void Function(
    Pointer<NativeFunction<RegCreateLazyForEachCall>>);
typedef CppRegCreateLazyForEachCall = void Function(
    Pointer<NativeFunction<RegCreateLazyForEachCall>>);

typedef CreateLazyForEachChildCall = Void Function(Int32, Int32);
typedef CppCreateLazyForEachChildCall = void Function(int, int);

void createLazyForEach(LazyForEachAttributes lazyForEachAttributes) {
  print('dart createLazyForEach');
  objLists[curDepth]
      .add(createLazyForEachRenderObject(lazyForEachAttributes.framenodeId));
}

class LazyForEachRegister {
  LazyForEachRegister(this.nativeApi);
  final DynamicLibrary nativeApi;
  void init() {
    CppRegCreateLazyForEachCall regCreateLazyForEachCall =
        nativeApi.lookupFunction<RegistCreateLazyForEachCall,
            CppRegCreateLazyForEachCall>("registerCreateLazyForEach");
    regCreateLazyForEachCall(Pointer.fromFunction(createLazyForEach));
  }
}

void handlePointerSignal(PointerSignalEvent event) {
  print('received pointer signal');
}

void handlePointerDown(PointerDownEvent event) {
  print('received porinter down');
}

RenderBox createLazyForEachRenderObject(int nodeId) {
  ScrollManager mgr = ScrollManager(
    physics:
        const ClampingScrollPhysics(parent: AlwaysScrollableScrollPhysics()),
  );
  mgr.init();

  RenderBox renderView = _createRenderView(nodeId, mgr.position);
  RenderIgnorePointer ignorePointer =
      RenderIgnorePointer(ignoring: false, child: renderView);

  SemanticsProperties properties = SemanticsProperties();
  RenderSemanticsAnnotations semanticsAnnotations =
      RenderSemanticsAnnotations(properties: properties, child: ignorePointer);

  SemanticsGestureDelegate semantics =
      DefaultSemanticsGestureDelegate(mgr.gestureRecognizers);

  RenderRawGestureDetector gestureDetector = RenderRawGestureDetector(
      content: semanticsAnnotations,
      semantics: semantics,
      gestures: mgr.gestureRecognizers);
  gestureDetector.init();

  RenderPointerListener pointerListener = RenderPointerListener(
      onPointerDown: gestureDetector.handlePointerDown,
      child: semanticsAnnotations);

  RenderSemanticsGestureHandler gestureHandler = RenderSemanticsGestureHandler(
      behavior: HitTestBehavior.opaque, child: pointerListener);
  semantics.assignSemantics(gestureHandler);

  RenderScrollSemantics scrollSemantics = RenderScrollSemantics(
      position: mgr.position,
      allowImplicitScrolling: mgr.physics!.allowImplicitScrolling,
      semanticChildCount: 30,
      child: gestureHandler);

  return scrollSemantics;
}

// 创建单个列表项的 RenderBox
RenderBox _createListItem(int nodeId, int index) {
  DynamicLibrary nativeApi = DynamicLibrary.open('libflutter_glue.so');
  CppCreateLazyForEachChildCall createLazyForEachChildCall =
      nativeApi.lookupFunction<CreateLazyForEachChildCall,
          CppCreateLazyForEachChildCall>('createLazyForEachChild');
  createLazyForEachChildCall(nodeId, index);
  RenderBox result = objLists[curDepth].last as RenderBox;
  objLists[curDepth].removeLast();
  // RenderBox result = RenderParagraph(
  //   TextSpan(
  //     text: "text",
  //     style: TextStyle(
  //       fontSize: 30,
  //       color: Colors.black,
  //     ),
  //   ),
  //   textDirection: TextDirection.ltr,
  // );
  // RenderBox textBox = RenderParagraph(
  //   TextSpan(
  //     text: "text",
  //     style: TextStyle(
  //       fontSize: 30,
  //       color: Colors.black,
  //     ),
  //   ),
  //   textDirection: TextDirection.ltr,
  // );
  // final image = ImageCreater.asset(
  //   'images/icon.png',
  //   cacheHeight: 40,
  //   cacheWidth: 40,
  // );
  // image.init();
  // RenderBox imageBox = RenderConstrainedBox(
  //   additionalConstraints: BoxConstraints.tightFor(width: 40.0, height: 40.0),
  //   child: image.build(),
  // );
  // RenderBox result = RenderConstrainedBox(
  //     additionalConstraints: BoxConstraints.tightFor(width: 100, height: 100),
  //     child: RenderDecoratedBox(
  //       decoration: BoxDecoration(color: Color(0xFFFFFFFF)),
  //       child: RenderFlex(
  //         direction: Axis.vertical,
  //         textDirection: TextDirection.ltr,
  //         mainAxisAlignment: MainAxisAlignment.center,
  //         children: [textBox, imageBox],
  //       )
  //     )
  //   );
  return result;
}

RenderBox _createRenderView(int nodeId, offset) {
  final SliverListChildManager sliverListManager =
      SliverListChildManager(builder: (int index) {
    final RenderBox item = _createListItem(nodeId, index);
    return item;
  });

  final RenderViewport viewport = RenderViewport(
    crossAxisDirection: AxisDirection.right,
    offset: offset,
    cacheExtent: 0.0,
    children: [sliverListManager.getRenderSliverList()],
  );

  final RenderDecoratedBox root = RenderDecoratedBox(
    decoration: const BoxDecoration(
      color: Color(0xFFFFFFFF),
    ),
    child: viewport,
  );

  return root;
}

class SliverListChildManager extends RenderSliverBoxChildManager {
  SliverListChildManager({required this.builder})
      : _children = List<RenderBox?>.empty(growable: true),
        list = null;

  final RenderBox Function(int) builder;
  final List<RenderBox?> _children;
  RenderSliverList? list;

  RenderSliverList getRenderSliverList() {
    list ??= RenderSliverList(childManager: this);
    return list!;
  }

  @override
  int get childCount => _children.length;

  @override
  void didAdoptChild(RenderBox child) {
    // 当子项被采用时调用
  }

  @override
  void didFinishLayout() {
    // 当布局完成时调用
  }

  @override
  void didStartLayout() {
    // 当布局开始时调用
  }

  @override
  void didUnadoptChild(RenderBox child) {
    // 当子项未被采用时调用
  }

  @override
  void setDidUnderflow(bool value) {
    // 当内容不足时调用
  }

  @override
  void createChild(int index, {required RenderBox? after}) {
    assert(index >= 0 && index <= _children.length);
    final RenderBox newChild = builder(index);
    final SliverMultiBoxAdaptorParentData parentData =
        SliverMultiBoxAdaptorParentData();
    parentData.index = index;
    newChild.parentData = parentData;
    if (index == _children.length) {
      _children.add(newChild);
    } else {
      assert(_children[index] == null);
      _children[index] = newChild;
    }
    list!.insert(newChild, after: index == 0 ? null : _children[index - 1]);
  }

  @override
  void removeChild(RenderBox child) {
    final SliverMultiBoxAdaptorParentData parentData =
        child.parentData as SliverMultiBoxAdaptorParentData;
    final int index = parentData.index!;
    assert(index >= 0 && index < _children.length);
    list!.remove(_children[index]!);
    _children[index] = null;
  }

  @override
  double estimateMaxScrollOffset(
    SliverConstraints constraints, {
    int? firstIndex,
    int? lastIndex,
    double? leadingScrollOffset,
    double? trailingScrollOffset,
  }) {
    assert(lastIndex! >= firstIndex!);
    final int reifiedCount = lastIndex! - firstIndex! + 1;
    final double averageExtent = (trailingScrollOffset! - leadingScrollOffset!) / reifiedCount;
    if (lastIndex == childCount - 1) {
      return trailingScrollOffset! + averageExtent;
    }
    final int remainingCount = childCount - lastIndex - 1;
    return trailingScrollOffset + averageExtent * remainingCount;
  }
}
