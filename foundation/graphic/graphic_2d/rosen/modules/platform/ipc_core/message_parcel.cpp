/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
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

#include "message_parcel.h"

#include "iremote_object.h"

namespace Keels {
MessageParcel::MessageParcel()
    : Parcel(), writeRawDataFd_(-1), readRawDataFd_(-1), kernelMappedWrite_(nullptr), kernelMappedRead_(nullptr),
      rawData_(nullptr), rawDataSize_(0)
{}

MessageParcel::MessageParcel(Allocator* allocator)
    : Parcel(allocator), writeRawDataFd_(-1), readRawDataFd_(-1), kernelMappedWrite_(nullptr),
      kernelMappedRead_(nullptr), rawData_(nullptr), rawDataSize_(0)
{}

MessageParcel::~MessageParcel() {}

bool MessageParcel::WriteRemoteObject(const sptr<IRemoteObject>& object)
{
    (void)object;
    return false;
}

sptr<IRemoteObject> MessageParcel::ReadRemoteObject()
{
    return nullptr;
}

bool MessageParcel::WriteFileDescriptor(int fd)
{
    return false;
}

int MessageParcel::ReadFileDescriptor()
{
    return -1;
}

bool MessageParcel::WriteInterfaceToken(const std::u16string& name)
{
    (void)name;
    return false;
}

std::u16string MessageParcel::ReadInterfaceToken()
{
    return u"";
}

bool MessageParcel::WriteRawData(const void* data, size_t size)
{
    (void)data;
    (void)size;
    return false;
}

const void* MessageParcel::ReadRawData(size_t size)
{
    (void)size;
    return nullptr;
}
} // namespace Keels
