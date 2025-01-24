import 'package:flutter/rendering.dart';
import 'package:flutter/material.dart';
import 'package:ffi/ffi.dart';
import 'dart:ui' as ui;
import 'dart:ffi';
import 'root_box.dart';

// Define a struct to hold divider attributes
final class DividerAttributes extends Struct {
  @Int32()
  external int framenodeId; // ID of the frame node
  @Double()
  external double width; // Width of the divider
  @Double()
  external double height; // Height of the divider
  @Double()
  external double thickness; // Thickness of the divider line
  @Uint32()
  external int color; // Color of the divider
}

// Define function types for FFI calls
typedef RegCreateDividerCall = Void Function(DividerAttributes);
typedef RegistCreateDividerCall = Void Function(
    Pointer<NativeFunction<RegCreateDividerCall>>);
typedef CppRegCreateDividerCall = void Function(
    Pointer<NativeFunction<RegCreateDividerCall>>);

// Custom RenderBox for rendering a divider
class RenderCustomDivider extends RenderBox {
  double _height; // Height of the divider
  double _thickness; // Thickness of the divider line
  Color _color; // Color of the divider
  double? _width; // Optional width of the divider

  RenderCustomDivider({
    required double height,
    required double thickness,
    required Color color,
    double? width,
  })  : _height = height,
        _thickness = thickness,
        _color = color,
        _width = width;

  // Setter for height
  set height(double value) {
    if (_height != value) {
      _height = value;
      markNeedsLayout();
    }
  }

  // Setter for thickness
  set thickness(double value) {
    if (_thickness != value) {
      _thickness = value;
      markNeedsLayout();
    }
  }

  // Setter for color
  set color(Color value) {
    if (_color != value) {
      _color = value;
      markNeedsPaint();
    }
  }

  // Setter for width
  set width(double? value) {
    if (_width != value) {
      _width = value;
      markNeedsLayout();
    }
  }

  @override
  void performLayout() {
    // Set the size of the divider
    final double dividerWidth =
        _width ?? constraints.maxWidth; // Use specified width or default
    size = ui.Size(dividerWidth, _height);
  }

  @override
  void paint(PaintingContext context, Offset offset) {
    final Paint paint = Paint()
      ..color = _color
      ..strokeWidth = _thickness;

    // Draw a horizontal line
    final double y = offset.dy + _height / 2;
    context.canvas.drawLine(
      Offset(offset.dx, y),
      Offset(offset.dx + size.width, y), // Use calculated width
      paint,
    );
  }
}

// Function to create a divider based on attributes
void createDivider(DividerAttributes dividerAttributes) {
  print("dart createDivider");
  print("curDepth: $curDepth");
  print("lastDepth: $lastDepth");
  final divider_height = dividerAttributes.height;
  final divider_width = dividerAttributes.width;
  final divider_thickness = dividerAttributes.thickness;
  final divider_color = dividerAttributes.color;
  Color dividerColor = Color(divider_color);
  objLists[curDepth].add(RenderCustomDivider(
      height: divider_height,
      width: divider_width,
      thickness: divider_thickness,
      color: dividerColor));
}

// Class to register the divider creation function with native code
class DividerRegister {
  DividerRegister(this.nativeApi) {}
  final DynamicLibrary nativeApi;

  void init() {
    // Look up the native function and register the Dart function
    CppRegCreateDividerCall regCreateDividerCall = nativeApi.lookupFunction<
        RegistCreateDividerCall,
        CppRegCreateDividerCall>("registerCreateDivider");
    regCreateDividerCall(Pointer.fromFunction(createDivider));
  }
}
