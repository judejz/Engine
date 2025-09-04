/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "frame_saver.h"

#include <map>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

#include "frame_info.h"
#include "sandbox_utils.h"

namespace OHOS {
namespace Rosen {

FrameSaver::FrameSaver()
{

}

FrameSaver::~FrameSaver()
{
    ofs_.close();
}

void FrameSaver::SaveFrameEvent(const FrameEventType& type, int64_t timeNs)
{
}
} // namespace Rosen
} // namespace OHOS
