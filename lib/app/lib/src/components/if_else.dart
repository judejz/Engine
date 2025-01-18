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

  RenderBox result = objLists[lastDepth].last as RenderBox;
  objLists[lastDepth].removeLast();

  IfElseObject obj = ifElseObjs[framenodeId]!;
  obj.branchs[branchId] = result;
  obj._curBranch = branchId;
}

void createIfElseObj(IfElseAttributes ifElseAttribute) {
  IfElseObject ifElseObject = IfElseObject();
  ifElseObjs[ifElseAttribute.framenodeId] = ifElseObject;
  createIfElseBranch(ifElseAttribute.framenodeId, ifElseAttribute.branch);
  objLists[curDepth].add(ifElseObject);
}

/// layout info for children
class ContainerParentData extends ContainerBoxParentData<RenderBox> {
  double spacing = 10; // spacing between children
}

/// using ContainerRenderObjectMixin to manage multiple children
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

  void _addChild(RenderBox child, double spacing) {
    child.parentData = ContainerParentData()..spacing = spacing;
    add(child);
    // markNeedsLayout();
  }

  void _removeChild(RenderBox child) {
    remove(child);
    // markNeedsLayout();
  }

  // update children and mark dirty
  void _updateChildren(RenderBox newChild) {
    // changing render tree in layout process, mark dirty in next frame
    SchedulerBinding.instance.addPostFrameCallback((_) {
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
      markNeedsLayout(); // mark layout dirty in next frame
    });
    // markNeedsLayout();
  }

  void _updateChildSpacing(RenderBox child, double newSpacing) {
    final ContainerParentData childParentData =
        child.parentData as ContainerParentData;
    childParentData.spacing = newSpacing;
    // markNeedsLayout();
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

    double yOffset = 0; // y axis offset for child

    // traverse through all children for layout
    RenderBox? child = firstChild;
    while (child != null) {
      final ContainerParentData childParentData =
          child.parentData as ContainerParentData;

      child.layout(constraints, parentUsesSize: true);
      childParentData.offset = Offset(0, yOffset);

      // update yOffset according to child layout
      yOffset += child.size.height + childParentData.spacing;

      child = childParentData.nextSibling;
    }

    // set parent size
    size = constraints.constrain(ui.Size(200, yOffset));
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

// // only for debuging IFELSE RenderObject as a independent object
// int selectBranch = 0;
// void onTap() {
//   if (selectBranch == 0) {
//     print('Set Branch to 1');
//     selectBranch = 1;
//   } else {
//     print('Set Branch to 0');
//     selectBranch = 0;
//   }
// }
// 
// void simIfElseProj() {
//   ButtonCreater creater = ButtonCreater();
//   final button = creater.createButton(onTap);
// 
//   final ifElseAttribute = calloc<IfElseAttributes>().ref;
//   ifElseAttribute.framenodeId = 1;
//   ifElseAttribute.branch = 1;
//   IfElseObject ifElseObject = createIfElseObj(ifElseAttribute);
// 
//   objLists[0] = [];
//   objLists[0].add(RenderParagraph(
//     TextSpan(
//       text: 'test',
//       style: TextStyle(
//         fontSize: 50,
//         color: Colors.red,
//       ),
//     ),
//     textDirection: TextDirection.ltr,
//   ));
//   createIfElseBranch(1, 0);
// 
//   objLists[0].add(RenderParagraph(
//     TextSpan(
//       text: 'branch',
//       style: TextStyle(
//         fontSize: 50,
//         color: Colors.blue,
//       ),
//     ),
//     textDirection: TextDirection.ltr,
//   ));
//   createIfElseBranch(1, 1);
// 
//   List<RenderBox> contents = [ifElseObject, button];
//   RenderFlex flex = RenderFlex(
//       direction: Axis.vertical,
//       textDirection: TextDirection.ltr,
//       mainAxisAlignment: MainAxisAlignment.center,
//       children: contents);
// 
//   objLists[0].add(flex);
// }
// 