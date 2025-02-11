import 'package:flutter/rendering.dart';

/// Flex layout alignment options with axis constraints and code conversion 
enum FlexAlign {
  AUTO(0),
 
  /// Align to the start of the axis (valid for both main and cross axes)
  FLEX_START(1),
 
  /// Align to the center of the axis (valid for both main and cross axes)
  CENTER(2),
 
  /// Align to the end of the axis (valid for both main and cross axes)
  FLEX_END(3),
 
  /// Stretch items along cross axis (cross axis only)
  STRETCH(4),
 
  /// Align based on text baseline (cross axis only)
  BASELINE(5),
 
  /// Distribute items evenly with space between (main axis only)
  SPACE_BETWEEN(6),
 
  /// Distribute items with space around them (main axis only)
  SPACE_AROUND(7),
 
  /// Distribute items with equal space around (main axis only)
  SPACE_EVENLY(8),
 
  /// Custom spacing configuration (main axis only)
  SPACE_CUSTOMIZATION(9);
 
  final int code;
  const FlexAlign(this.code);
 
  /// Convert integer to FlexAlign enum 
  /// 
  /// Throws [ArgumentError] if code is invalid 
  static FlexAlign fromCode(int code) {
    for (final align in FlexAlign.values) {
      if (align.code == code) {
        return align;
      }
    }
    throw ArgumentError('Invalid FlexAlign code: $code');
  }
 
  /// Get corresponding integer code 
  int get codeValue => code;
}

MainAxisAlignment getMainAxisAlign(FlexAlign align) {
  const alignMap = {
    FlexAlign.FLEX_START: MainAxisAlignment.start,
    FlexAlign.CENTER: MainAxisAlignment.center,
    FlexAlign.FLEX_END: MainAxisAlignment.end,
    FlexAlign.SPACE_BETWEEN: MainAxisAlignment.spaceBetween,
    FlexAlign.SPACE_AROUND: MainAxisAlignment.spaceAround,
    FlexAlign.SPACE_EVENLY: MainAxisAlignment.spaceEvenly,
  };
  return alignMap[align] ?? MainAxisAlignment.center;
}