#ifndef KEELS_LIB_UI_KEY_H_
#define KEELS_LIB_UI_KEY_H_

#include <string>
#include <optional>
#include <cassert>
#include <iostream>
#include <sstream>
#include <iomanip>
#include "flutter/lib/base/duration.h"

namespace keels{

/// The type of a key event.
// Must match the KeyEventType enum in ui/window/key_data.h.
enum class KeyEventType {
    /// The key is pressed.
    down,
  
    /// The key is released.
    up,
  
    /// The key is held, causing a repeated key input.
    repeat
};

inline std::string label(KeyEventType keyEventType) {
    switch(keyEventType) {
        case KeyEventType::down : return "Key Down";
        case KeyEventType::up : return "Key Up";
        case KeyEventType::repeat: return "Key Repeat";
    }
}


/// The source device for the key event.
///
/// Not all platforms supply an accurate type.
// Must match the KeyEventDeviceType enum in ui/window/key_data.h.
enum class KeyEventDeviceType {
    /// The device is a keyboard.
    keyboard,
  
    /// The device is a directional pad on something like a television remote
    /// control or similar.
    directionalPad,
  
    /// The device is a gamepad button
    gamepad,
  
    /// The device is a joystick button
    joystick,
  
    /// The device is a device connected to an HDMI bus.
    hdmi
};

inline std::string label(KeyEventDeviceType keyEventDeviceType){
    switch(keyEventDeviceType) {
      case KeyEventDeviceType::keyboard: return "Keyboard";
      case KeyEventDeviceType::directionalPad: return "Directional Pad";
      case KeyEventDeviceType::gamepad: return  "Gamepad";
      case KeyEventDeviceType::joystick: return  "Joystick";
      case KeyEventDeviceType::hdmi: return  "HDMI";
    }
}

struct KeyData {
    KeyData(Duration timeStamp,
            KeyEventType type,
            int64_t physical,
            int64_t logical,
            std::optional<std::string> character,
            bool synthesized,
            KeyEventDeviceType deviceType = KeyEventDeviceType::keyboard):
            timeStamp(timeStamp),type(type),deviceType(deviceType),physical(physical),
            logical(logical),character(std::move(character)),synthesized(synthesized) {}
    
    /// Time of event dispatch, relative to an arbitrary timeline.
    ///
    /// For synthesized events, the [timeStamp] might not be the actual time that
    /// the key press or release happens.
    Duration timeStamp;
    
    /// The type of the event.
    KeyEventType type;
    
    /// Describes what type of device (keyboard, directional pad, etc.) this event
    /// originated from.
    KeyEventDeviceType deviceType;
    
    /// The key code for the physical key that has changed.
    int64_t physical;
    
    /// The key code for the logical key that has changed.
    int64_t logical;
    
    /// Character input from the event.
    ///
    /// Ignored for up events.
    std::optional<std::string> character;
    
    /// If [synthesized] is true, this event does not correspond to a native
    /// event.
    ///
    /// Although most of Flutter's keyboard events are transformed from native
    /// events, some events are not based on native events, and are synthesized
    /// only to conform Flutter's key event model (as documented in the
    /// `HardwareKeyboard` class in the framework).
    ///
    /// For example, some key downs or ups might be lost when the window loses
    /// focus. Some platforms provide ways to query whether a key is being held.
    /// If the embedder detects an inconsistency between its internal record and
    /// the state returned by the system, the embedder will synthesize a
    /// corresponding event to synchronize the state without breaking the event
    /// model.
    ///
    /// As another example, macOS treats CapsLock in a special way by sending down
    /// and up events at the down of alternate presses to indicate the direction
    /// in which the lock is toggled instead of that the physical key is going. A
    /// macOS embedder should normalize the behavior by converting a native down
    /// event into a down event followed immediately by a synthesized up event,
    /// and the native up event also into a down event followed immediately by a
    /// synthesized up event.
    ///
    /// Synthesized events do not have a trustworthy [timeStamp], and should not
    /// be processed as if the key actually went down or up at the time of the
    /// callback.
    ///
    /// [KeyRepeatEvent] is never synthesized.
    bool synthesized;

    // Returns the bits that are not included in [valueMask], shifted to the
    // right.
    //
    // For example, if the input is 0x12abcdabcd, then the result is 0x12.
    //
    // This is mostly equivalent to a right shift, resolving the problem that
    // JavaScript only support 32-bit bitwise operations and needs to use division
    // instead.
    static int64_t _nonValueBits(int64_t n) {
        const int64_t valueMask = 0x000FFFFFFFF;
        // `n >> valueMaskWidth` is equivalent to `n / divisorForValueMask`.
        const int64_t divisorForValueMask = valueMask + 1;
        const int64_t valueMaskWidth = 32;

        // Equivalent to assert(divisorForValueMask == (1 << valueMaskWidth)).
        const int64_t firstDivisorWidth = 28;
        assert(divisorForValueMask == (1 << firstDivisorWidth) * (1 << (valueMaskWidth - firstDivisorWidth)));

        // JS only supports up to 2^53 - 1, therefore non-value bits can only
        // contain (maxSafeIntegerWidth - valueMaskWidth) bits.
        const int maxSafeIntegerWidth = 52;
        const int nonValueMask = (1 << (maxSafeIntegerWidth - valueMaskWidth)) - 1;

        // dart would detect if we are on web, but keels only run on phone
        return (n >> valueMaskWidth) & nonValueMask;
    }

    std::string _logicalToString() {
        std::stringstream ss;
        ss << "0x" << std::hex << this->logical;
        std::string result =  ss.str();
        
        int planeNum = KeyData::_nonValueBits(this->logical) & 0x0FF;
        std::string planeDescription; 
        switch (planeNum) {
            case 0x000: planeDescription = " (Unicode)";
            case 0x001: planeDescription = " (Unprintable)";
            case 0x002: planeDescription = " (Flutter)";
            case 0x011: planeDescription = " (Android)";
            case 0x012: planeDescription = " (Fuchsia)";
            case 0x013: planeDescription = " (iOS)";
            case 0x014: planeDescription = " (macOS)";
            case 0x015: planeDescription = " (GTK)";
            case 0x016: planeDescription = " (Windows)";
            case 0x017: planeDescription = " (Web)";
            case 0x018: planeDescription = " (GLFW)";
        }
        return result + planeDescription;
    }

    std::string _escapeCharacter() {
        if (!this->character.has_value()) {
          return "<none>";
        }
        if (character.value()=="\n") return "\\n";
        else if (character.value()=="\t") return "\\t";
        else if (character.value()=="\r") return "\\r";
        else if (character.value()=="\b") return "\\b";
        else if (character.value()=="\f") return "\\f";
        else return character.value();
    }

    std::string _quotedCharCode() {
        if (!this->character.has_value()) {
          return "";
        }
        std::stringstream ss;
        ss << "0x";
        for(size_t idx=0; idx<this->character.value().size();idx++) {
            if(idx!=0) ss << " ";
            ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(this->character.value().at(idx));
        }
        return ss.str();
    }

    
    std::string toString() {
        std::stringstream ss;
        ss << "KeyData" << label(this->type) << ", ";
        ss << "physical: 0x" << std::hex << this->physical << ", ";
        ss << "logical: " << _logicalToString() << ", ";
        ss << "character: " << _escapeCharacter() << _quotedCharCode();
        if (this->synthesized) ss << ", synthesized";
        return ss.str();
    }

    std::string toStringFull() {
        std::stringstream ss;
        ss << "KeyData(type:" << label(this->type) << ", ";
        ss << "deviceType:" << label(this->deviceType) << ", ";
        ss << "timeStamp:" << this->timeStamp.toString() << ", ";
        ss << "physical: 0x" << std::hex << this->physical << ", ";
        ss << "logical: 0x" << std::hex << this->logical << ", ";
        ss << "character: " << _escapeCharacter() << ", ";
        ss << "synthesized:" << this->synthesized;
        return ss.str();    
    }








};


}
#endif
