import 'package:flutter/rendering.dart';
import 'package:ffi/ffi.dart';
import 'dart:ffi';

import 'root_box.dart';
import '../helpers/image_create.dart';

final class ImageAttributes extends Struct {
  @Int32()
  external int framenodeId;
  external Pointer<Utf8> imageSource;
  @Double()
  external double width;
  @Double()
  external double height;
}

typedef RegCreateImageCall = Void Function(ImageAttributes);
typedef RegistCreateImageCall = Void Function(
    Pointer<NativeFunction<RegCreateImageCall>>);
typedef CppRegCreateImageCall = void Function(
    Pointer<NativeFunction<RegCreateImageCall>>);

void createImage(ImageAttributes imageAttributes) {
  print("dart createImage");
  print("curDepth: $curDepth");
  print("lastDepth: $lastDepth");
  final imageSource = imageAttributes.imageSource.toDartString();
  final imageHeight = imageAttributes.height;
  final imageWidth = imageAttributes.width;
  final image = ImageCreater.asset(
    imageSource,
    cacheHeight: imageHeight.toInt(),
    cacheWidth: imageWidth.toInt(),
  );
  image.init();
  RenderBox result = RenderConstrainedBox(
    additionalConstraints: BoxConstraints.tightFor(width: imageWidth, height: imageHeight),
    child: image.build(),
  );
  objLists[curDepth].add(result);
}

class ImageRegister {
  ImageRegister(this.nativeApi) {}
  final DynamicLibrary nativeApi;
  void init() {
    CppRegCreateImageCall regCreateImageCall =
        nativeApi.lookupFunction<RegistCreateImageCall, CppRegCreateImageCall>(
            "registerCreateImage");
    regCreateImageCall(Pointer.fromFunction(createImage));
  }
}
