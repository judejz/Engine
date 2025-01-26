import 'package:flutter/rendering.dart';
import 'package:ffi/ffi.dart';
import 'dart:ffi';

import 'root_box.dart';

import '../helpers/semantics.dart'; // [TODO] temporary solution to fix constrains for lazyforeach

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

typedef RegCreateColumnCall = Void Function(ColumnAttributes);
typedef RegistCreateColumnCall = Void Function(
    Pointer<NativeFunction<RegCreateColumnCall>>);
typedef CppRegCreateColumnCall = void Function(
    Pointer<NativeFunction<RegCreateColumnCall>>);

void createColumn(ColumnAttributes columnAttributes) {
  print("dart createColumn");
  print("curDepth: $curDepth");
  print("lastDepth: $lastDepth");
  List<RenderBox> subComponentList = [];
  RenderBox? subComponent = null;
  for (RenderObject obj in objLists[lastDepth]) {
    subComponent = obj as RenderBox;
    subComponentList.add(subComponent);
  }
  final columnWidth = columnAttributes.width;
  final columnHeight = columnAttributes.height;
  print("columnWidth:${columnWidth}");
  print("columnHeight:${columnHeight}");

  // [TODO] temporary solution to fix constrains for lazyforeach
  bool onlyLazyForEach = subComponentList.length == 1 &&
      subComponentList.last is RenderScrollSemantics;
  if (onlyLazyForEach) {
    subComponentList.add(RenderConstrainedBox(
        additionalConstraints:
            BoxConstraints.tightFor(width: columnWidth, height: columnHeight),
        child: subComponentList.last));
    subComponentList.removeAt(0);
  }

  final backgroundColor = columnAttributes.backgroundColor;
  Color columnBackgroundcolor = Color(backgroundColor);
  objLists[curDepth].add(RenderConstrainedBox(
      additionalConstraints:
          BoxConstraints.tightFor(width: columnWidth, height: columnHeight),
      child: RenderDecoratedBox(
          decoration: BoxDecoration(color: columnBackgroundcolor),
          child: RenderFlex(
            direction: Axis.vertical,
            textDirection: TextDirection.ltr,
            mainAxisAlignment: MainAxisAlignment.center,
            mainAxisSize: MainAxisSize.min,
            children: subComponentList,
          ))));
  objLists[lastDepth].clear();
}

class ColumnRegister {
  ColumnRegister(this.nativeApi) {}
  final DynamicLibrary nativeApi;
  void init() {
    CppRegCreateColumnCall regCreateColumnCall = nativeApi.lookupFunction<
        RegistCreateColumnCall, CppRegCreateColumnCall>("registerCreateColumn");
    regCreateColumnCall(Pointer.fromFunction(createColumn));
  }
}
