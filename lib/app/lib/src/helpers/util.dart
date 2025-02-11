import 'package:flutter/rendering.dart';

MainAxisAlignment getMainAxisAlignString(String align) {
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