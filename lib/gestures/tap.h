#ifndef FLUTTER_LIB_GESTURES_TAP_H_
#define FLUTTER_LIB_GESTURES_TAP_H_

#include "flutter/lib/gestures/arena.h"
#include "flutter/lib/gestures/constants.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/recognizer.h"
#include <functional>
#include <memory>
#include <optional>
#include <queue>

namespace keels {
/// Details for [GestureTapDownCallback], such as position.
///
/// See also:
///
///  * [GestureDetector.onTapDown], which receives this information.
///  * [TapGestureRecognizer], which passes this information to one of its
///  callbacks.
class TapDownDetails {
 public:
  TapDownDetails(const Offset& globalPosition = Offset::zero,
                 std::optional<Offset> localPosition = std::nullopt,
                 std::optional<PointerDeviceKind> kind = std::nullopt);
  /// The global position at which the pointer contacted the screen.
  const Offset& getGlobalPosition() const;
  /// The local position at which the pointer contacted the screen.
  const Offset& getLocalPosition() const;
  /// The kind of the device that initiated the event.
  std::optional<PointerDeviceKind>& getKind();
  const std::optional<PointerDeviceKind> &getKind() const;

  private:
  const Offset globalPosition_;
  const Offset localPosition_;
  std::optional<PointerDeviceKind> kind_;
};

/// Details for [GestureTapUpCallback], such as position.
///
/// See also:
///
///  * [GestureDetector.onTapUp], which receives this information.
///  * [TapGestureRecognizer], which passes this information to one of its
///  callbacks.
class TapUpDetails {
 public:
  TapUpDetails(const Offset& globalPosition = Offset::zero,
               std::optional<Offset> localPosition = std::nullopt,
               PointerDeviceKind kind = PointerDeviceKind::UNKNOWN);
  /// The global position at which the pointer contacted the screen.
  const Offset& getGlobalPosition() const;
  /// The local position at which the pointer contacted the screen.
  const Offset& getLocalPosition() const;
  /// The kind of the device that initiated the event.
  const PointerDeviceKind& getKind() const;

 private:
  const Offset globalPosition_;
  const Offset localPosition_;
  const PointerDeviceKind kind_;
};

/// {@template flutter.gestures.tap.GestureTapDownCallback}
/// Signature for when a pointer that might cause a tap has contacted the
/// screen.
///
/// The position at which the pointer contacted the screen is available in the
/// `details`.
/// {@endtemplate}
///
/// See also:
///
///  * [GestureDetector.onTapDown], which matches this signature.
///  * [TapGestureRecognizer], which uses this signature in one of its
///  callbacks.
using GestureTapDownCallback = std::function<void(const TapDownDetails&)>;
/// {@template flutter.gestures.tap.GestureTapUpCallback}
/// Signature for when a pointer that will trigger a tap has stopped contacting
/// the screen.
///
/// The position at which the pointer stopped contacting the screen is available
/// in the `details`.
/// {@endtemplate}
///
/// See also:
///
///  * [GestureDetector.onTapUp], which matches this signature.
///  * [TapGestureRecognizer], which uses this signature in one of its
///  callbacks.
using GestureTapUpCallback = std::function<void(const TapUpDetails&)>;
/// Signature for when a tap has occurred.
///
/// See also:
///
///  * [GestureDetector.onTap], which matches this signature.
///  * [TapGestureRecognizer], which uses this signature in one of its
///  callbacks.
using GestureTapCallback = std::function<void()>;
/// Signature for when the pointer that previously triggered a
/// [GestureTapDownCallback] will not end up causing a tap.
///
/// See also:
///
///  * [GestureDetector.onTapCancel], which matches this signature.
///  * [TapGestureRecognizer], which uses this signature in one of its
///  callbacks.
using GestureTapCancelCallback = std::function<void()>;

/// A base class for gesture recognizers that recognize taps.
///
/// Gesture recognizers take part in gesture arenas to enable potential gestures
/// to be disambiguated from each other. This process is managed by a
/// [GestureArenaManager].
///
/// A tap is defined as a sequence of events that starts with a down, followed
/// by optional moves, then ends with an up. All move events must contain the
/// same `buttons` as the down event, and must not be too far from the initial
/// position. The gesture is rejected on any violation, a cancel event, or
/// if any other recognizers wins the arena. It is accepted only when it is the
/// last member of the arena.
///
/// The [BaseTapGestureRecognizer] considers all the pointers involved in the
/// pointer event sequence as contributing to one gesture. For this reason,
/// extra pointer interactions during a tap sequence are not recognized as
/// additional taps. For example, down-1, down-2, up-1, up-2 produces only one
/// tap on up-1.
///
/// The [BaseTapGestureRecognizer] can not be directly used, since it does not
/// define which buttons to accept, or what to do when a tap happens. If you
/// want to build a custom tap recognizer, extend this class by overriding
/// [isPointerAllowed] and the handler methods.
///
/// See also:
///
///  * [TapGestureRecognizer], a ready-to-use tap recognizer that recognizes
///    taps of the primary button and taps of the secondary button.
///  * [ModalBarrier], a widget that uses a custom tap recognizer that accepts
///    any buttons.
class BaseTapGestureRecognizer : public PrimaryPointerGestureRecognizer {
 public:
  BaseTapGestureRecognizer(
      const std::string& debugOwner,
      std::optional<std::set<PointerDeviceKind>> supportedDevices,
      std::optional<AllowedButtonsFilter> allowedButtonsFilter);

  virtual ~BaseTapGestureRecognizer() = default;

  std::string debugDescription() const override;
  bool isSentTapDown() const;
  bool isWonArenaForPrimaryPointer() const;
  std::shared_ptr<PointerDownEvent>& getDownEvent();
  std::shared_ptr<PointerUpEvent>& getUpEvent();

  std::string getType() override {
    return "BaseTapGestureRecognizer";
  }

 protected:
  /// A pointer has contacted the screen, which might be the start of a tap.
  ///
  /// This triggers after the down event, once a short timeout ([deadline]) has
  /// elapsed, or once the gesture has won the arena, whichever comes first.
  ///
  /// The parameter `down` is the down event of the primary pointer that started
  /// the tap sequence.
  ///
  /// If this recognizer doesn't win the arena, [handleTapCancel] is called
  /// next. Otherwise, [handleTapUp] is called next.
  virtual void handleTapDown(const std::shared_ptr<PointerDownEvent>& down) = 0;
  /// A pointer has stopped contacting the screen, which is recognized as a tap.
  ///
  /// This triggers on the up event if the recognizer wins the arena with it
  /// or has previously won.
  ///
  /// The parameter `down` is the down event of the primary pointer that started
  /// the tap sequence, and `up` is the up event that ended the tap sequence.
  ///
  /// If this recognizer doesn't win the arena, [handleTapCancel] is called
  /// instead.
  virtual void handleTapUp(const std::shared_ptr<PointerDownEvent>& down,
                           const std::shared_ptr<PointerUpEvent>& up) = 0;
  /// A pointer that previously triggered [handleTapDown] will not end up
  /// causing a tap.
  ///
  /// This triggers once the gesture loses the arena if [handleTapDown] has
  /// been previously triggered.
  ///
  /// The parameter `down` is the down event of the primary pointer that started
  /// the tap sequence; `cancel` is the cancel event, which might be null;
  /// `reason` is a short description of the cause if `cancel` is null, which
  /// can be "forced" if other gestures won the arena, or "spontaneous"
  /// otherwise.
  ///
  /// If this recognizer wins the arena, [handleTapUp] is called instead.
  virtual void handleTapCancel(const std::shared_ptr<PointerDownEvent>& down,
                               const std::shared_ptr<PointerCancelEvent> cancel,
                               const std::string& reason) = 0;

  virtual void acceptGesture(int pointer) override;
  virtual void rejectGesture(int pointer) override;
  virtual void didExceedDeadline() override;
  virtual void handlePrimaryPointer(
      std::shared_ptr<PointerEvent> event) override;
  virtual void addAllowedPointer(const PointerDownEvent& event) override;
  virtual void resolve(const GestureDisposition& disposition) override;

 protected:
  virtual void startTrackingPointer(
      int pointer,
      std::shared_ptr<Matrix4> transform =
          std::make_shared<Matrix4>(Matrix4::identity()));
  void checkDown();
  void checkUp();
  void checkCancel(const std::shared_ptr<PointerCancelEvent> event,
                   const std::string& note);
  void reset();

  bool sentTapDown_ = false;
  bool wonArenaForPrimaryPointer_ = false;
  std::shared_ptr<PointerDownEvent> down_ = nullptr;
  std::shared_ptr<PointerUpEvent> up_ = nullptr;
};

/// Recognizes taps.
///
/// Gesture recognizers take part in gesture arenas to enable potential gestures
/// to be disambiguated from each other. This process is managed by a
/// [GestureArenaManager].
///
/// [TapGestureRecognizer] considers all the pointers involved in the pointer
/// event sequence as contributing to one gesture. For this reason, extra
/// pointer interactions during a tap sequence are not recognized as additional
/// taps. For example, down-1, down-2, up-1, up-2 produces only one tap on up-1.
///
/// [TapGestureRecognizer] competes on pointer events of [kPrimaryButton] only
/// when it has at least one non-null `onTap*` callback, on events of
/// [kSecondaryButton] only when it has at least one non-null `onSecondaryTap*`
/// callback, and on events of [kTertiaryButton] only when it has at least
/// one non-null `onTertiaryTap*` callback. If it has no callbacks, it is a
/// no-op.
///
/// {@template flutter.gestures.tap.TapGestureRecognizer.allowedButtonsFilter}
/// The [allowedButtonsFilter] argument only gives this recognizer the
/// ability to limit the buttons it accepts. It does not provide the
/// ability to recognize any buttons beyond the ones it already accepts:
/// kPrimaryButton, kSecondaryButton or kTertiaryButton. Therefore, a
/// combined value of `kPrimaryButton & kSecondaryButton` would be ignored,
/// but `kPrimaryButton | kSecondaryButton` would be allowed, as long as
/// only one of them is selected at a time.
/// {@endtemplate}
///
/// See also:
///
///  * [GestureDetector.onTap], which uses this recognizer.
///  * [MultiTapGestureRecognizer]
class TapGestureRecognizer : public BaseTapGestureRecognizer {
 public:
  explicit TapGestureRecognizer(
      const std::string& debugOwner = "TapGestureRecognizer",
      std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
      std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt);
  // 回调函数指针
  GestureTapDownCallback onTapDown{};
  GestureTapUpCallback onTapUp{};
  GestureTapCallback onTap{};
  GestureTapCancelCallback onTapCancel{};
  GestureTapCallback onSecondaryTap{};
  GestureTapUpCallback onSecondaryTapUp{};
  GestureTapDownCallback onSecondaryTapDown{};
  GestureTapCancelCallback onSecondaryTapCancel{};
  GestureTapUpCallback onTertiaryTapUp{};
  GestureTapDownCallback onTertiaryTapDown{};
  GestureTapCancelCallback onTertiaryTapCancel{};

  std::string debugDescription() const override;

  std::string getType() override {
    return "TapGestureRecognizer";
  }

 protected:
  void handleTapDown(const std::shared_ptr<PointerDownEvent>& down) override;
  void handleTapUp(const std::shared_ptr<PointerDownEvent>& down,
                   const std::shared_ptr<PointerUpEvent>& up) override;
  void handleTapCancel(const std::shared_ptr<PointerDownEvent>& down,
                       const std::shared_ptr<PointerCancelEvent> cancel,
                       const std::string& reason) override;

  bool isPointerAllowed(const PointerDownEvent& event) override;
private:
//  template <typename T>
//  void invokeCallback(const std::string& name, T&& callback) {
//    callback();
//  }
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_TAP_H_