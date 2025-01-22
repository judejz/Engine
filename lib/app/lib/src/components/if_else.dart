import 'package:flutter/material.dart';
import 'package:flutter/rendering.dart';
import 'package:flutter/scheduler.dart';
import 'package:ffi/ffi.dart';
import 'dart:ffi';
import 'dart:math';
import 'dart:ui' as ui;
import 'root_box.dart';

// attributes for IfElse component
final class IfElseAttributes extends Struct {
  @Int32()
  external int nodeId;
  @Int32()
  external int branch;
}

typedef RegCreateIfElseCall = Void Function(IfElseAttributes);
typedef RegistCreateIfElseCall = Void Function(
    Pointer<NativeFunction<RegCreateIfElseCall>>);
typedef CppRegCreateIfElseCall = void Function(
    Pointer<NativeFunction<RegCreateIfElseCall>>);
typedef SetIfElseBranchCall = Void Function(Int32, Int32);
typedef RegistSetIfElseBranchCall = Void Function(
    Pointer<NativeFunction<SetIfElseBranchCall>>);
typedef DartRegSetIfElseBranchCall = void Function(
    Pointer<NativeFunction<SetIfElseBranchCall>>);
typedef CreateIfElseBranchCall = Void Function(Int32, Int32);
typedef DartCreateIfElseBranchCall = void Function(int, int);
typedef ProcessIfElseBranchCall = Void Function(Int32);
typedef DartProcessIfElseBranchCall = void Function(int);

// recording of all IfElse components, for ffi calling
Map<int, IfElseObject> ifElseObjs = <int, IfElseObject>{};

class IfElseRegister {
  IfElseRegister(DynamicLibrary api) {nativeApi = api;}
  static DynamicLibrary? nativeApi = null;
  static DartProcessIfElseBranchCall? createIfElseBranchCall = null;

  // regist createIfElseObj to c++ for IfElse creation
  void init() {
    CppRegCreateIfElseCall regCreateIfElseCall = nativeApi!.lookupFunction<
        RegistCreateIfElseCall, CppRegCreateIfElseCall>("registerCreateIfElse");
    regCreateIfElseCall(Pointer.fromFunction(createIfElseObj));

    // function provided to c++ for branch change notify
    final DynamicLibrary ffiApi = DynamicLibrary.open("libcj_frontend_ffi.so");;
    DartRegSetIfElseBranchCall registerNotifyIfElseBranch = ffiApi.lookupFunction<
        RegistSetIfElseBranchCall, DartRegSetIfElseBranchCall>("registerNotifyIfElseBranch");
    registerNotifyIfElseBranch(Pointer.fromFunction(notifyBranchChange));

    createIfElseBranchCall = nativeApi!.lookupFunction<
        ProcessIfElseBranchCall, DartProcessIfElseBranchCall>("processIfElseBranchNode");
  }
}

void notifyBranchChange(int nodeId, int branchId) {
  if (!ifElseObjs.containsKey(nodeId)) {
    print("dart notifyBranchChange no coresponding IfElse Object");
    return;
  }
  // call c++ to create RenderObj from IfElse Node
  IfElseRegister.createIfElseBranchCall!(nodeId);
  // setBranch and attch subnode to IfElseNode
  setIfElseBranch(nodeId, branchId);
}

// set branch for specified IfElse component, and create branch content if needed
// nodeId is the index of IfElse component
// branchId is targeted branch number
void setIfElseBranch(int nodeId, int branchId) {
  print("dart createIfElseBranch");
  if (!ifElseObjs.containsKey(nodeId)) {
    print("dart createIfElseBranch no coresponding IfElse Object");
    return;
  }

  IfElseObject obj = ifElseObjs[nodeId]!;
  if (obj.curBranch == branchId) {
    print('Setting current IfElse branch to current branch');
    return;
  }

  // [FIXME] crush when using cached lazyforeach object
  // if (!obj.branchs.containsKey(branchId)) {
    RenderBox result = objLists[lastDepth].last as RenderBox;
    objLists[lastDepth].removeLast();
    obj.branchs[branchId] = result;
  // }
  obj.curBranch = branchId;
  obj.markNeedsLayout();
  obj.updateChildIfNecessary();
}


// create a IfElse component
void createIfElseObj(IfElseAttributes ifElseAttribute) {
  IfElseObject ifElseObject = IfElseObject();
  ifElseObjs[ifElseAttribute.nodeId] = ifElseObject;
  setIfElseBranch(ifElseAttribute.nodeId, ifElseAttribute.branch);
  objLists[curDepth].add(ifElseObject);
}

/// layout info for children
class ContainerParentData extends ContainerBoxParentData<RenderBox> {
  ContainerParentData({this.spacing = 10}) {}
  double spacing; // spacing between children
}

/// using ContainerRenderObjectMixin to manage multiple children
class IfElseObject extends RenderBox
    with ContainerRenderObjectMixin<RenderBox, ContainerParentData> {
  IfElseObject({Map<int, RenderObject>? branchArg}) {
    branchs = branchArg ?? <int, RenderObject>{};
  }

  // FIXME: when to cache branch
  Map<int, RenderObject> branchs = <int, RenderObject>{};

  int curBranch = -1;
  int _lastBranch = -1;

  @override
  void setupParentData(RenderObject child) {
    if (child.parentData is! ContainerParentData) {
      child.parentData = ContainerParentData();
    }
  }

  void _addChild(RenderBox child, double spacing) {
    child.parentData = ContainerParentData(spacing: spacing);
    add(child);
  }

  void _removeChild(RenderBox child) {
    remove(child);
  }

  // update children and mark dirty
  void _updateChildren(RenderBox newChild) {
    // remove original child
    RenderBox? child = firstChild;
    while (child != null) {
      final ContainerParentData childParentData =
          child.parentData as ContainerParentData;
      remove(child);
      child = childParentData.nextSibling;
    }

    // add new child
    add(newChild);
    markNeedsLayout();
  }

  void _updateChildSpacing(RenderBox child, double newSpacing) {
    final ContainerParentData childParentData =
        child.parentData as ContainerParentData;
    childParentData.spacing = newSpacing;
  }

  // checkout child component when branch is changed
  void updateChildIfNecessary() {
    if (curBranch == _lastBranch) {
      return;
    }
    _lastBranch = curBranch;
    if (!branchs.containsKey(curBranch)) {
      return;
    }
    _updateChildren(branchs[curBranch] as RenderBox);
    // markNeedsLayout(); // mark layout dirty in next frame
  }

  @override
  void performLayout() {
    updateChildIfNecessary();

    double xOffset = 0;
    double yOffset = 0; // y axis offset for child

    // traverse through all children for layout
    // children are vertical placed
    RenderBox? child = firstChild;
    while (child != null) {
      final ContainerParentData childParentData =
          child.parentData as ContainerParentData;

      child.layout(constraints, parentUsesSize: true);
      childParentData.offset = Offset(0, yOffset);

      // update Offset according to child layout
      xOffset = max(child.size.width, xOffset);
      yOffset += (yOffset == 0)
          ? child.size.height
          : childParentData.spacing + child.size.height;

      child = childParentData.nextSibling;
    }

    // set size
    size = constraints.constrain(ui.Size(xOffset, yOffset));
  }

  @override
  void paint(PaintingContext context, Offset offset) {
    // traverse through all children for painting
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
    // traverse through all children for hittest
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
