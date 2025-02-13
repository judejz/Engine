// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "painting.h"
#include <algorithm>
#include <cassert>
#include <sstream>
#include <iomanip> // For hex output formatting
#include "include/core/SkString.h" // For SkString

namespace keels {

// Helper functions to access the data_ array.  These perform the necessary
// casts and byte offsets.  Saves us from having to update all the offsets if
// we add more data to the Paint class.

namespace {

// These inline functions read and write values from the data_ buffer.  They *must*
// be static and they *must* take the data_ pointer as the first argument,
// otherwise the computed offsets will be wrong (because of the implicit "this"
// pointer).

// Getting values
inline bool GetIsAntiAlias(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kIsAntiAliasIndex * 4)) == 0;
}

inline uint32_t GetColor(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const uint32_t*>(data.data() + (Paint::kColorIndex * 4));
}

inline int32_t GetBlendMode(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kBlendModeIndex * 4));
}

inline int32_t GetStyle(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kStyleIndex * 4));
}

inline float GetStrokeWidth(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const float*>(data.data() + (Paint::kStrokeWidthIndex * 4));
}

inline int32_t GetStrokeCap(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kStrokeCapIndex * 4));
}

inline int32_t GetStrokeJoin(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kStrokeJoinIndex * 4));
}

inline float GetStrokeMiterLimit(const std::array<uint8_t, Paint::kDataByteCount>& data) {
  return *reinterpret_cast<const float*>(data.data() + (Paint::kStrokeMiterLimitIndex * 4));
}
inline int32_t GetFilterQuality(const std::array<uint8_t, Paint::kDataByteCount>& data) {
    return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kFilterQualityIndex * 4));
}

inline int32_t GetMaskFilterType(const std::array<uint8_t, Paint::kDataByteCount>& data)
{
    return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kMaskFilterIndex * 4));
}

inline int32_t GetMaskFilterBlurStyle(const std::array<uint8_t, Paint::kDataByteCount>& data)
{
    return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kMaskFilterBlurStyleIndex * 4));
}
inline float GetMaskFilterSigma(const std::array<uint8_t, Paint::kDataByteCount>& data)
{
    return *reinterpret_cast<const float*>(data.data() + (Paint::kMaskFilterSigmaIndex * 4));
}

inline int32_t GetInvertColors(const std::array<uint8_t, Paint::kDataByteCount>& data) {
    return *reinterpret_cast<const int32_t*>(data.data() + (Paint::kInvertColorIndex * 4));
}

// Setting Values

inline void SetIsAntiAlias(std::array<uint8_t, Paint::kDataByteCount>& data, bool value) {
  *reinterpret_cast<int32_t*>(data.data() + (Paint::kIsAntiAliasIndex * 4)) = value ? 0 : 1;
}

inline void SetColor(std::array<uint8_t, Paint::kDataByteCount>& data, uint32_t value) {
  *reinterpret_cast<uint32_t*>(data.data() + (Paint::kColorIndex * 4)) = value;
}

inline void SetBlendMode(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value) {
  *reinterpret_cast<int32_t*>(data.data() + (Paint::kBlendModeIndex * 4)) = value;
}

inline void SetStyle(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value) {
  *reinterpret_cast<int32_t*>(data.data() + (Paint::kStyleIndex * 4)) = value;
}

inline void SetStrokeWidth(std::array<uint8_t, Paint::kDataByteCount>& data, float value) {
  *reinterpret_cast<float*>(data.data() + (Paint::kStrokeWidthIndex * 4)) = value;
}

inline void SetStrokeCap(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value) {
  *reinterpret_cast<int32_t*>(data.data() + (Paint::kStrokeCapIndex * 4)) = value;
}

inline void SetStrokeJoin(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value) {
  *reinterpret_cast<int32_t*>(data.data() + (Paint::kStrokeJoinIndex * 4)) = value;
}

inline void SetStrokeMiterLimit(std::array<uint8_t, Paint::kDataByteCount>& data, float value) {
  *reinterpret_cast<float*>(data.data() + (Paint::kStrokeMiterLimitIndex * 4)) = value;
}

inline void SetFilterQuality(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value) {
    *reinterpret_cast<int32_t*>(data.data() + (Paint::kFilterQualityIndex * 4)) = value;
}
inline void SetMaskFilterType(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value)
{
    *reinterpret_cast<int32_t*>(data.data() + (Paint::kMaskFilterIndex * 4)) = value;
}

inline void SetMaskFilterBlurStyle(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value)
{
    *reinterpret_cast<int32_t*>(data.data() + (Paint::kMaskFilterBlurStyleIndex * 4)) = value;
}
inline void SetMaskFilterSigma(std::array<uint8_t, Paint::kDataByteCount>& data, float value)
{
    *reinterpret_cast<float*>(data.data() + (Paint::kMaskFilterSigmaIndex * 4)) = value;
}

inline void SetInvertColors(std::array<uint8_t, Paint::kDataByteCount>& data, int32_t value) {
  *reinterpret_cast<int32_t*>(data.data() + (Paint::kInvertColorIndex * 4)) = value;
}

}  // namespace

Paint::Paint() = default;

std::array<std::shared_ptr<RefCnt>, Paint::kObjectCount> Paint::EnsureObjectsInitialized()
{
    return  objects_;
}

bool Paint::isAntiAlias() const {
  return GetIsAntiAlias(data_);
}

void Paint::setIsAntiAlias(bool value) {
    SetIsAntiAlias(data_, value);
}

Color Paint::color() const {
  return Color(static_cast<uint32_t>(GetColor(data_) ^ kColorDefault));
}

void Paint::setColor(Color value) {
    SetColor(data_, value.value() ^ kColorDefault);
}

BlendMode Paint::blendMode() const {
  return static_cast<BlendMode>(GetBlendMode(data_) ^ kBlendModeDefault);
}

void Paint::setBlendMode(BlendMode value) {
    SetBlendMode(data_, static_cast<int32_t>(value) ^ kBlendModeDefault);
}

PaintingStyle Paint::style() const {
  return static_cast<PaintingStyle>(GetStyle(data_));
}

void Paint::setStyle(PaintingStyle value) {
  SetStyle(data_, static_cast<int32_t>(value));
}

double Paint::strokeWidth() const {
  return static_cast<double>(GetStrokeWidth(data_));
}

void Paint::setStrokeWidth(double value) {
  SetStrokeWidth(data_, static_cast<float>(value));
}

StrokeCap Paint::strokeCap() const {
  return static_cast<StrokeCap>(GetStrokeCap(data_));
}

void Paint::setStrokeCap(StrokeCap value) {
    SetStrokeCap(data_, static_cast<int32_t>(value));
}

StrokeJoin Paint::strokeJoin() const {
  return static_cast<StrokeJoin>(GetStrokeJoin(data_));
}

void Paint::setStrokeJoin(StrokeJoin value) {
   SetStrokeJoin(data_, static_cast<int32_t>(value));
}

double Paint::strokeMiterLimit() const {
  return static_cast<double>(GetStrokeMiterLimit(data_));
}

void Paint::setStrokeMiterLimit(double value) {
  SetStrokeMiterLimit(data_, static_cast<float>(value - kStrokeMiterLimitDefault));
}
std::optional<MaskFilter> Paint::maskFilter() const {
    auto type = GetMaskFilterType(data_);
    switch (type)
    {
    case MaskFilter::_TypeNone:
        return std::nullopt;
    case MaskFilter::_TypeBlur:
        return MaskFilter::MakeBlur(
            static_cast<BlurStyle>(GetMaskFilterBlurStyle(data_)),
            static_cast<double>(GetMaskFilterSigma(data_)));
    default:
        return std::nullopt; //Avoid warning
    }
}

//FIXME: The optional reference may cause performance issue.
void Paint::setMaskFilter(const std::optional<MaskFilter>& value) {
    if (!value.has_value())
    {
        SetMaskFilterType(data_, MaskFilter::_TypeNone);
        SetMaskFilterBlurStyle(data_, 0);
        SetMaskFilterSigma(data_, 0.0f);
        return;
    }
    SetMaskFilterType(data_, MaskFilter::_TypeBlur);
    SetMaskFilterBlurStyle(data_, static_cast<int32_t>(value.value().style()));
    SetMaskFilterSigma(data_, static_cast<float>(value.value().sigma()));
    return;
}

FilterQuality Paint::filterQuality() const
{
    return static_cast<FilterQuality>(GetFilterQuality(data_));
}
void Paint::setFilterQuality(FilterQuality value)
{
    SetFilterQuality(data_, static_cast<int32_t>(value));
}

std::shared_ptr<Shader> Paint::shader() const
{
    // It is the caller's responsibility to manage lifetime of returned object.
    return  std::static_pointer_cast<Shader>(objects_[kShaderIndex]);
}
void Paint::setShader(const std::shared_ptr<Shader>& value)
{
    if (value && dynamic_cast<FragmentShader*>(value.get())) {
        if (!dynamic_cast<FragmentShader*>(value.get())->_validateSamplers()) {
          throw std::runtime_error("Invalid FragmentShader : missing sampler");
        }
    }
     objects_[kShaderIndex] = value;
}

std::shared_ptr<ColorFilter> Paint::colorFilter() const
{
    return  std::static_pointer_cast<ColorFilter>(objects_[kColorFilterIndex]);
}
void Paint::setColorFilter(const std::shared_ptr<ColorFilter>& value)
{
    objects_[kColorFilterIndex] = value;
}
std::shared_ptr<ImageFilter> Paint::imageFilter() const
{
    return  std::static_pointer_cast<ImageFilter>(objects_[kImageFilterIndex]);
}
void Paint::setImageFilter(const std::shared_ptr<ImageFilter>& value)
{
    objects_[kImageFilterIndex] = value;
}

bool Paint::invertColors() const
{
    return GetInvertColors(data_) == 1;
}
void Paint::setInvertColors(bool value)
{
    SetInvertColors(data_, value ? 1 : 0);
}

std::string Paint::toString() const {
    std::stringstream result;
    result << "Paint(";

    if (style() == PaintingStyle::kStroke) {
        result << style();
        if (strokeWidth() != 0.0) {
            result << " " << std::fixed << std::setprecision(1) << strokeWidth();
        } else {
            result << " hairline";
        }
        if (strokeCap() != StrokeCap::kButt) {
            result << " " << strokeCap();
        }
        if (strokeJoin() == StrokeJoin::kMiter) {
            if (strokeMiterLimit() != kStrokeMiterLimitDefault) {
                result << " " << strokeJoin() << " up to " << std::fixed << std::setprecision(1) << strokeMiterLimit();
            }
        } else {
            result << " " << strokeJoin();
        }
        result << "; ";
    }
    if (!isAntiAlias()) {
        result << "antialias off; ";
    }
    if (color() != Color(kColorDefault)) {
        result << color() << "; ";
    }
    if (blendMode().index != kBlendModeDefault) {
        result << blendMode() << "; "; // Assuming BlendMode has an index member.
    }

    //FIXME: the std::shared_ptr<T>.get() may cause performance issue.
    if (colorFilter() != nullptr) {
        result << "colorFilter: " << colorFilter().get()->toString() << "; ";
    }
    if (maskFilter().has_value()) {
      result << "maskFilter: " << maskFilter().value().toString() << "; ";
    }
    if(filterQuality() != FilterQuality::kNone){
        result << "filterQuality: " << filterQuality() << "; ";
    }

    if (shader() != nullptr) {
        result << "shader: " << shader().get()->toString() << "; ";
    }
    if(imageFilter() != nullptr){
        result << "imageFilter: " << imageFilter().get()->toString() << "; ";
    }

    if (invertColors()) {
        result << "invert: " << invertColors();
    }
    result << ")";

    return result.str();
}

std::string MaskFilter::toString() const {
    std::stringstream stream;
    stream << "MaskFilter.blur(" << style_ << ", " << std::fixed << std::setprecision(1) << sigma_ << ")";
    return stream.str();
}

std::shared_ptr<ColorFilter> ColorFilter::MakeMode(Color color, BlendMode blend_mode)
{
    return std::make_shared<DlColorFilter>(std::make_shared<_ColorFilter>(color, blend_mode));
}

std::shared_ptr<ColorFilter> ColorFilter::MakeMatrix(const std::vector<float>& matrix)
{
    if(matrix.size() != 20)
    {
        throw std::invalid_argument("Color Matrix must have 20 entries.");
    }
    return std::make_shared<DlColorFilter>(std::make_shared<_ColorFilter>(matrix));
}

std::shared_ptr<ColorFilter> ColorFilter::MakeLinearToSrgbGamma()
{
    return std::make_shared<DlColorFilter>(std::make_shared<_ColorFilter>(true));
}
std::shared_ptr<ColorFilter> ColorFilter::MakeSrgbToLinearGamma()
{
    return std::make_shared<DlColorFilter>(std::make_shared<_ColorFilter>(false));
}

bool ColorFilter::operator==(const ColorFilter& other) const {

    //FIXME: The performance of this approach need to be tested.
    return  _native_filter->creator_type() == other._native_filter->creator_type() &&
            _native_filter->color() == other._native_filter->color() &&
            _native_filter->blend_mode() == other._native_filter->blend_mode() &&
            _native_filter->matrix() == other._native_filter->matrix();
}

//Implements for DlColorFilter which is a wrapper for ColorFilter.
DlColorFilter::DlColorFilter(std::shared_ptr<_ColorFilter> filter):
ColorFilter(filter)
{}

std::string DlColorFilter::_shortDescription() const
{
    return _native_filter->_shortDescription();
}

std::shared_ptr<ImageFilter> DlColorFilter::_toNativeImageFilter() const
{
    return  std::make_shared<_ImageFilter>(shared_from_this());
}
std::shared_ptr<_ColorFilter> DlColorFilter::_toNativeColorFilter() const
{
    return _native_filter;
}

_ColorFilter::_ColorFilter(Color color, BlendMode blend_mode)
    : color_(color), blend_mode_(blend_mode), creator_type_(kTypeMode) {
}

_ColorFilter::_ColorFilter(const std::vector<float>& matrix)
    : matrix_(matrix), creator_type_(kTypeMatrix)
{
}

_ColorFilter::_ColorFilter(bool linear_to_srgb_gamma)
    : linear_to_srgb_gamma_(linear_to_srgb_gamma),
      creator_type_(linear_to_srgb_gamma ? kTypeLinearToSrgbGamma : kTypeSrgbToLinearGamma) {
}

std::string _ColorFilter::_shortDescription() const
{
    std::stringstream result;
    switch (creator_type_) {
    case kTypeMode:
        result << "ColorFilter.mode(" << color_.toString() << ", " << static_cast<int>(blend_mode_) << ")";
        break;
    case kTypeMatrix:
    {
        result << "ColorFilter.matrix([";
        for (size_t i = 0; i < matrix_.size(); ++i) {
            result << matrix_[i];
            if (i < matrix_.size() - 1) {
                result << ", ";
            }
        }
        result << "])";
    }
        break;
    case kTypeLinearToSrgbGamma:
        result << "ColorFilter.linearToSrgbGamma()";
        break;
    case kTypeSrgbToLinearGamma:
        result << "ColorFilter.srgbToLinearGamma()";
        break;
    default:
         result << "unknow ColorFilter";
        break;
    }
    return result.str();
}


}  // namespace keels