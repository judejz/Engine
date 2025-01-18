import 'package:flutter/rendering.dart';
import 'package:flutter/material.dart';

import 'root_box.dart';
import '../helpers/semantics.dart';
import '../helpers/gestures.dart';

typedef OnTapFuncType = void Function();
// void onTap() {
//   print('pressing button');
// }

void onSignalDown(PointerDownEvent event) {
  print('pressing signal down');
}

class ButtonCreater {
  RenderBox createButton(OnTapFuncType onTap) {
    // only support text button for now
    final text = RenderParagraph(
      TextSpan(
        text: 'button',
        style: TextStyle(
          fontSize: 50,
          color: Colors.red,
        ),
      ),
      textDirection: TextDirection.ltr,
    );

    // manager classes for button behavior
    ButtonGestureManager buttonGestureManager =
        ButtonGestureManager(onTap: onTap);
    buttonGestureManager.init();
    SemanticsGestureDelegate semantics =
        DefaultSemanticsGestureDelegate(buttonGestureManager.gestures);
    RenderRawGestureDetector gestureDetector = RenderRawGestureDetector(
        content: text,
        semantics: semantics,
        gestures: buttonGestureManager.gestures);
    gestureDetector.init();

    RenderPointerListener pointerListener = RenderPointerListener(
        onPointerDown: gestureDetector.handlePointerDown, child: text);

    RenderSemanticsGestureHandler gestureHandler =
        RenderSemanticsGestureHandler(
            onTap: onTap,
            behavior: HitTestBehavior.opaque,
            child: pointerListener);

    // regist to semantic tree
    semantics.assignSemantics(gestureHandler);

    return gestureHandler;
  }
}
