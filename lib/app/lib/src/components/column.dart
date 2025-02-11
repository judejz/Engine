import 'package:flutter/rendering.dart';
import 'package:ffi/ffi.dart';
import 'dart:ffi';

import 'root_box.dart';
import '../helpers/semantics.dart';

final class ColumnAttributes extends Struct {
  @Int32()
  external int framenodeId;
  @Double()
  external double width;
  @Double()
  external double height;
  @Uint32()
  external int backgroundColor;
  external Pointer<Utf8> mainAxisAlignStr;
}

typedef RegCreateColumnCall = Void Function(ColumnAttributes);
typedef RegistCreateColumnCall = Void Function(
    Pointer<NativeFunction<RegCreateColumnCall>>);
typedef CppRegCreateColumnCall = void Function(
    Pointer<NativeFunction<RegCreateColumnCall>>);

MainAxisAlignment _getMainAxisAlignString(String align) {
  const alignMap = {
    'Start': MainAxisAlignment.start,
    'Center': MainAxisAlignment.center,
    'End': MainAxisAlignment.end,
    'SpaceBetween': MainAxisAlignment.spaceBetween,
    'SpaceAround': MainAxisAlignment.spaceAround,
    'SpaceEvenly': MainAxisAlignment.spaceEvenly,
  };
  return alignMap[align] ?? MainAxisAlignment.center;
}

void createColumn(ColumnAttributes columnAttributes) {
  print("dart createColumn");
  print("curDepth: $curDepth");
  print("lastDepth: $lastDepth");
  List<RenderBox> subComponentList = [];
  RenderBox? subComponent = null;
  MainAxisAlignment? mainAxisAlignment;
  mainAxisAlignment = _getMainAxisAlignString(columnAttributes.mainAxisAlignStr.toDartString());
  RenderFlex renderFlex = RenderFlex(
    direction: Axis.vertical,
    textDirection: TextDirection.ltr,
    mainAxisAlignment: mainAxisAlignment,
  );
  for (RenderObject obj in objLists[lastDepth]) {
    subComponent = obj as RenderBox;
    // handle flexible children
    if (subComponent is RenderScrollSemantics) {
      renderFlex.setupParentData(subComponent);
      FlexParentData parentData = subComponent.parentData as FlexParentData;
      parentData.flex = 1;
    }
    subComponentList.add(subComponent);
  }
  renderFlex.addAll(subComponentList);
  final columnWidth = columnAttributes.width;
  final columnHeight = columnAttributes.height;
  final backgroundColor = columnAttributes.backgroundColor;
  Color columnBackgroundcolor = Color(backgroundColor);
  objLists[curDepth].add(
    RenderConstrainedBox(
      additionalConstraints: BoxConstraints.tightFor(width: columnWidth, height: columnHeight),
      child: RenderDecoratedBox(
        decoration: BoxDecoration(color: columnBackgroundcolor),
        child: renderFlex,
      )
    )
  );
  objLists[lastDepth].clear();
}

class ColumnRegister {
  ColumnRegister(this.nativeApi) {}
  final DynamicLibrary nativeApi;
  void init() {
    CppRegCreateColumnCall regCreateColumnCall =
        nativeApi.lookupFunction<RegistCreateColumnCall, CppRegCreateColumnCall>(
            "registerCreateColumn");
    regCreateColumnCall(Pointer.fromFunction(createColumn));
  }
}
