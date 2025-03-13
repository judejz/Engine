// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/semantics/string_attribute.h"

#include "flutter/fml/logging.h"
#include "flutter/lib/ui/ui_dart_state.h"
#include "third_party/tonic/dart_args.h"
#include "third_party/tonic/dart_binding_macros.h"

#include <memory>
#include <utility>

namespace flutter {

NativeStringAttribute::NativeStringAttribute() {}

NativeStringAttribute::~NativeStringAttribute() {}

void NativeStringAttribute::initSpellOutStringAttribute(int32_t start,
                                                        int32_t end) {
  // auto native_string_attribute =
  // fml::MakeRefCounted<NativeStringAttribute>();
  auto spell_out_attribute = std::make_shared<SpellOutStringAttribute>();
  spell_out_attribute->start = start;
  spell_out_attribute->end = end;
  spell_out_attribute->type = StringAttributeType::kSpellOut;
  attribute_ = spell_out_attribute;
  // return native_string_attribute;
}

void NativeStringAttribute::initLocaleStringAttribute(int32_t start,
                                                      int32_t end,
                                                      std::string locale) {
  // auto native_string_attribute = fml::MakeRefCounted<NativeStringAttribute>();
  auto locale_attribute = std::make_shared<LocaleStringAttribute>();
  locale_attribute->start = start;
  locale_attribute->end = end;
  locale_attribute->type = StringAttributeType::kLocale;
  locale_attribute->locale = std::move(locale);
  attribute_ = locale_attribute;
  // return native_string_attribute;
}

const StringAttributePtr NativeStringAttribute::GetAttribute() const {
  return attribute_;
}

}  // namespace flutter
