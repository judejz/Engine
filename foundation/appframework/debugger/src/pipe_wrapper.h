/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef __DEBUGGER_PIPE_WRAPPER_H__
#define __DEBUGGER_PIPE_WRAPPER_H__

#include <unistd.h>

namespace debugger {
class PipeWrapper final {
public:
    PipeWrapper() = default;
    ~PipeWrapper()
    {
        CloseWriter();
        CloseReader();
    }

    bool CreatePipe()
    {
        int pipeFd[2] = { -1, -1 };
        if (pipe(pipeFd) == -1) {
            return false;
        }
        reader_ = pipeFd[0];
        writer_ = pipeFd[1];
        return true;
    }

    void CloseReader()
    {
        if (reader_ != -1) {
            close(reader_);
            reader_ = -1;
        }
    }

    void CloseWriter()
    {
        if (writer_ != -1) {
            close(writer_);
            writer_ = -1;
        }
    }

    int GetReader() const
    {
        return reader_;
    }

    int GetWriter() const
    {
        return writer_;
    }
private:
    int reader_ = -1;
    int writer_ = -1;
};
}   // namespace debugger
#endif