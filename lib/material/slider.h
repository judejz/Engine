#ifndef SLIDER_H
#define SLIDER_H

namespace keels {
    enum class SliderInteraction {
      /// Allows the user to interact with a [Slider] by tapping or sliding anywhere
      /// on the track.
      ///
      /// Essentially all possible interactions are allowed.
      ///
      /// This is different from [SliderInteraction.slideOnly] as when you try
      /// to slide anywhere other than the thumb, the thumb will move to the first
      /// point of contact.
      tapAndSlide,

      /// Allows the user to interact with a [Slider] by only tapping anywhere on
      /// the track.
      ///
      /// Sliding interaction is ignored.
      tapOnly,

      /// Allows the user to interact with a [Slider] only by sliding anywhere on
      /// the track.
      ///
      /// Tapping interaction is ignored.
      slideOnly,

      /// Allows the user to interact with a [Slider] only by sliding the thumb.
      ///
      /// Tapping and sliding interactions on the track are ignored.
      slideThumb
    };
}

#endif // SLIDER_H