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

enum class KeyEventType {
    down,
    up,
    repeat
};

inline std::string label(KeyEventType keyEventType) {
    switch(keyEventType) {
        case KeyEventType::down : return "Key Down";
        case KeyEventType::up : return "Key Up";
        case KeyEventType::repeat: return "Key Repeat";
    }
}

enum class KeyEventDeviceType {
    keyboard,
    directionalPad,
    gamepad,
    joystick,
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

    Duration timeStamp;
    KeyEventType type;
    KeyEventDeviceType deviceType;
    int64_t physical;
    int64_t logical;
    std::optional<std::string> character;
    bool synthesized;
    static int64_t _nonValueBits(int64_t n) {
        const int64_t valueMask = 0x000FFFFFFFF;
        const int64_t divisorForValueMask = valueMask + 1;
        const int64_t valueMaskWidth = 32;

        const int64_t firstDivisorWidth = 28;
        assert(divisorForValueMask == (1LL << firstDivisorWidth) * (1LL << (valueMaskWidth - firstDivisorWidth)));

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
