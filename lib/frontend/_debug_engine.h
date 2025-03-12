// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef _DEBUG_ENGINE_H_
#define _DEBUG_ENGINE_H_

#if defined(_DEBUG) && defined(FLUTTER_LINUX_COMPILATION)
namespace keels {
void DebugEngine();
}  // namespace flutter
#endif

#endif  // _DEBUG_ENGINE_H_
