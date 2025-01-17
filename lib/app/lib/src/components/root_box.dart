import 'package:flutter/rendering.dart';
import 'package:ffi/ffi.dart';
import 'package:flutter/foundation.dart';

List<List<RenderObject>> objLists = [[]];

BindingBase? root;

int curDepth = 0;
int lastDepth = 0;