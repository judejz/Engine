import 'package:flutter/rendering.dart';
import 'package:ffi/ffi.dart';
import 'dart:ffi';

import 'root_box.dart';
import '../helpers/util.dart';

final class RowAttributes extends Struct {
  @Int32()
  external int framenodeId;
  @Double()
  external double width;
  @Double()
  external double height;
  @Uint32()
  external int backgroundColor;
  @Int32()
  external int mainAxisAlignType;
}

typedef RegCreateRowCall = Void Function(RowAttributes);
typedef RegistCreateRowCall = Void Function(
    Pointer<NativeFunction<RegCreateRowCall>>);
typedef CppRegCreateRowCall = void Function(
    Pointer<NativeFunction<RegCreateRowCall>>);

void createRow(RowAttributes rowAttributes) {
  print("dart createRow");
  print("curDepth: $curDepth");
  print("lastDepth: $lastDepth");
  List<RenderBox> subComponentList = [];
  RenderBox? subComponent = null;
  for (RenderObject obj in objLists[lastDepth]) {
    // [TODO] handle flexible children
    subComponent = obj as RenderBox;
    subComponentList.add(subComponent);
  }
  final rowWidth = rowAttributes.width;
  final rowHeight = rowAttributes.height;
  final backgroundColor = rowAttributes.backgroundColor;
  Color rowBackgroundcolor = Color(backgroundColor);
  MainAxisAlignment? mainAxisAlignment;
  mainAxisAlignment = getMainAxisAlign(FlexAlign.fromCode(rowAttributes.mainAxisAlignType));
  objLists[curDepth].add(
    RenderConstrainedBox(
      additionalConstraints: BoxConstraints.tightFor(width: rowWidth, height: rowHeight),
      child: RenderDecoratedBox(
        decoration: BoxDecoration(color: rowBackgroundcolor),
        child: RenderFlex(
          direction: Axis.horizontal,
          textDirection: TextDirection.ltr,
          mainAxisAlignment: mainAxisAlignment,
          children: subComponentList,
        )
      )
    )
  );
  objLists[lastDepth].clear();
}

class RowRegister {
  RowRegister(this.nativeApi) {}
  final DynamicLibrary nativeApi;
  void init() {
    CppRegCreateRowCall regCreateRowCall =
        nativeApi.lookupFunction<RegistCreateRowCall, CppRegCreateRowCall>(
            "registerCreateRow");
    regCreateRowCall(Pointer.fromFunction(createRow));
  }
}
