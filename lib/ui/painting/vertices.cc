// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/vertices.h"

#include <algorithm>

#include "flutter/lib/ui/ui_dart_state.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/dart_library_natives.h"

namespace flutter {

IMPLEMENT_WRAPPERTYPEINFO(ui, Vertices);

Vertices::Vertices() {}

Vertices::~Vertices() {}

fml::RefPtr<Vertices> Vertices::init(
    int vertex_mode,
    const std::vector<float>& positions,
    const std::optional<std::vector<float>>& texture_coordinates,
    const std::optional<std::vector<int32_t>>& colors,
    const std::optional<std::vector<uint16_t>>& indices) {
  if (!positions.data()) {
    return nullptr;
  }

  DlVertices::Builder::Flags flags;
  if (texture_coordinates.has_value()) {
    flags = flags | DlVertices::Builder::kHasTextureCoordinates;
  }
  if (colors.has_value()) {
    flags = flags | DlVertices::Builder::kHasColors;
  }
  DlVertices::Builder builder(static_cast<DlVertexMode>(vertex_mode),
                              positions.size() / 2, flags,
                              indices.has_value() ? indices.value().size() : 0);

  if (!builder.is_valid()) {
    return nullptr;
  }

  // positions are required for SkVertices::Builder
  builder.store_vertices(positions.data());

  if (texture_coordinates.has_value()) {
    // SkVertices::Builder assumes equal numbers of elements
    FML_DCHECK(positions.size() == texture_coordinates.value().size());
    builder.store_texture_coordinates(texture_coordinates.value().data());
  }

  if (colors.has_value()) {
    // SkVertices::Builder assumes equal numbers of elements
    FML_DCHECK(positions.size() / 2 == colors.value().size());
    builder.store_colors(reinterpret_cast<const SkColor*>(colors.value().data()));
  }

  if (indices.has_value() && indices.value().size() > 0) {
    builder.store_indices(indices.value().data());
  }

  auto vertices = fml::MakeRefCounted<Vertices>();
  vertices->vertices_ = builder.build();

  return vertices;
}

void Vertices::dispose() {
  vertices_.reset();
}

}  // namespace flutter
