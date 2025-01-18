import 'package:flutter/rendering.dart';
import 'package:flutter/scheduler.dart';
import 'package:flutter/material.dart';
import 'package:ffi/ffi.dart';

import 'dart:ffi';
import 'dart:ui' as ui;

import 'root_box.dart';

import 'button.dart';

final class IfElseAttributes extends Struct {
  @Int32()
  external int framenodeId;
  @Int32()
  external int branch;
}

typedef RegCreateIfElseCall = Void Function(IfElseAttributes);
typedef RegistCreateIfElseCall = Void Function(
    Pointer<NativeFunction<RegCreateIfElseCall>>);
typedef CppRegCreateIfElseCall = void Function(
    Pointer<NativeFunction<RegCreateIfElseCall>>);

typedef CreateIfElseBranchCall = Void Function(Int32, Int32);
typedef CppCreateIfElseBranchCall = void Function(int, int);

Map<int, IfElseObject> ifElseObjs = <int, IfElseObject>{};

class IfElseRegister {
  IfElseRegister(this.nativeApi) {}
  final DynamicLibrary nativeApi;
  void init() {
    CppRegCreateIfElseCall regCreateIfElseCall = nativeApi.lookupFunction<
        RegistCreateIfElseCall, CppRegCreateIfElseCall>("registerCreateIfElse");
    regCreateIfElseCall(Pointer.fromFunction(createIfElseObj));
  }
}

void createIfElseBranch(int framenodeId, int branchId) {
  print("dart createIfElseBranch");
  if (!ifElseObjs.containsKey(framenodeId)) {
    print("dart createIfElseBranch no coresponding IfElse Object");
    return;
  }

  // DynamicLibrary nativeApi = DynamicLibrary.open('libflutter_glur.z.so');
  // CppCreateIfElseBranchCall createIfElseBranchCall = nativeApi.lookupFunction<
  //     CreateIfElseBranchCall, CppCreateIfElseBranchCall>('createIfElseBranch');
  // createIfElseBranchCall(framenodeId, branchId);
  RenderBox result = objLists[curDepth].last as RenderBox;
  objLists[curDepth].removeLast();

  IfElseObject obj = ifElseObjs[framenodeId]!;
  obj.branchs[branchId] = result;
  obj._curBranch = branchId;
}

IfElseObject createIfElseObj(IfElseAttributes ifElseAttribute) {
  IfElseObject ifElseObject = IfElseObject();
  ifElseObjs[ifElseAttribute.framenodeId] = ifElseObject;
  return ifElseObject;
}

/// 自定义 ParentData 类，存储子组件的布局信息
class ContainerParentData extends ContainerBoxParentData<RenderBox> {
  double spacing = 10; // 自定义的间距
}

/// 自定义 RenderObject，使用 ContainerRenderObjectMixin 管理多个子组件
class IfElseObject extends RenderBox
    with ContainerRenderObjectMixin<RenderBox, ContainerParentData> {
  IfElseObject({Map<int, RenderObject>? branchArg}) {
    branchs = branchArg ?? <int, RenderObject>{};
  }

  Map<int, RenderObject> branchs = <int, RenderObject>{};

  int get curBranch => _curBranch;
  set curBranch(int cur) {
    _curBranch = cur;
  }

  int _curBranch = -1;
  int _lastBranch = -1;

  @override
  void setupParentData(RenderObject child) {
    if (child.parentData is! ContainerParentData) {
      child.parentData = ContainerParentData();
    }
  }

  /// 动态添加子组件
  void _addChild(RenderBox child, double spacing) {
    child.parentData = ContainerParentData()..spacing = spacing;
    add(child);
    // markNeedsLayout(); // 标记需要重新布局
  }

  /// 动态删除子组件
  void _removeChild(RenderBox child) {
    remove(child);
    // markNeedsLayout(); // 标记需要重新布局
  }

  // 模拟动态更新
  void _updateChildren(RenderBox newChild) {
    // 在layout过程修改结构，无法直接更新，下一帧再操作
    SchedulerBinding.instance.addPostFrameCallback((_) {
      // 移除旧的子组件
      RenderBox? child = firstChild;
      while (child != null) {
        final ContainerParentData childParentData =
            child.parentData as ContainerParentData;
        remove(child);
        child = childParentData.nextSibling;
      }

      // 添加新的子组件
      add(newChild);
      markNeedsLayout(); // 在下一帧标记需要重新布局
    });
    // markNeedsLayout(); // 标记需要重新布局
  }

  /// 更新子组件的 spacing
  void _updateChildSpacing(RenderBox child, double newSpacing) {
    final ContainerParentData childParentData =
        child.parentData as ContainerParentData;
    childParentData.spacing = newSpacing;
    // markNeedsLayout(); // 标记需要重新布局
  }

  void updateChildIfNecessary() {
    // TODO: need keep origin when branch not changed
    // TODO: find branch change trigger
    // if (curBranch == _lastBranch) {
    //   return;
    // }
    _lastBranch = curBranch;
    if (!branchs.containsKey(curBranch)) {
      return;
    }
    _updateChildren(branchs[curBranch] as RenderBox);
  }

  @override
  void performLayout() {
    // TODO: need a better place to calculate child
    // curBranch = selectBranch;
    updateChildIfNecessary();

    double yOffset = 0; // 用于计算子组件的垂直位置

    // 遍历所有子组件并布局
    RenderBox? child = firstChild;
    while (child != null) {
      final ContainerParentData childParentData =
          child.parentData as ContainerParentData;

      // 布局子组件
      child.layout(constraints, parentUsesSize: true);

      // 设置子组件的位置
      childParentData.offset = Offset(0, yOffset);

      // 更新 yOffset，考虑子组件的高度和自定义的 spacing
      yOffset += child.size.height + childParentData.spacing;

      // 移动到下一个子组件
      child = childParentData.nextSibling;
    }

    // 设置父组件的大小
    size = constraints.constrain(ui.Size(200, yOffset));
  }

  @override
  void paint(PaintingContext context, Offset offset) {
    // 遍历所有子组件并绘制
    RenderBox? child = firstChild;
    while (child != null) {
      final ContainerParentData childParentData =
          child.parentData as ContainerParentData;
      context.paintChild(child, offset + childParentData.offset);
      child = childParentData.nextSibling;
    }
  }

  @override
  bool hitTestChildren(BoxHitTestResult result, {required Offset position}) {
    // 遍历所有子组件并命中测试
    RenderBox? child = lastChild;
    while (child != null) {
      final ContainerParentData childParentData =
          child.parentData as ContainerParentData;
      if (child.hitTest(result, position: position - childParentData.offset)) {
        return true;
      }
      child = childParentData.previousSibling;
    }
    return false;
  }
}

// 以下为debug 用，单独验证RenderObject工程正确性
int selectBranch = 0;
void onTap() {
  if (selectBranch == 0) {
    print('Set Branch to 1');
    selectBranch = 1;
  } else {
    print('Set Branch to 0');
    selectBranch = 0;
  }
}

void simIfElseProj() {
  ButtonCreater creater = ButtonCreater();
  final button = creater.createButton(onTap);

  final ifElseAttribute = calloc<IfElseAttributes>().ref;
  ifElseAttribute.framenodeId = 1;
  ifElseAttribute.branch = 1;
  IfElseObject ifElseObject = createIfElseObj(ifElseAttribute);

  objLists[0] = [];
  objLists[0].add(RenderParagraph(
    TextSpan(
      text: 'test',
      style: TextStyle(
        fontSize: 50,
        color: Colors.red,
      ),
    ),
    textDirection: TextDirection.ltr,
  ));
  createIfElseBranch(1, 0);

  objLists[0].add(RenderParagraph(
    TextSpan(
      text: 'branch',
      style: TextStyle(
        fontSize: 50,
        color: Colors.blue,
      ),
    ),
    textDirection: TextDirection.ltr,
  ));
  createIfElseBranch(1, 1);

  List<RenderBox> contents = [ifElseObject, button];
  RenderFlex flex = RenderFlex(
      direction: Axis.vertical,
      textDirection: TextDirection.ltr,
      mainAxisAlignment: MainAxisAlignment.center,
      children: contents);

  objLists[0].add(flex);
}
