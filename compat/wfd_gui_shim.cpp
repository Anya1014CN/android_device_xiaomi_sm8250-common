/*
 * Copyright (C) The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gui/Surface.h>
#include <gui/SurfaceComposerClient.h>

#include <new>
#include <optional>

using android::IBinder;
using android::IGraphicBufferProducer;
using android::sp;
using android::Surface;
using android::SurfaceComposerClient;

extern "C" void wfdLegacySurfaceConstructor(
        Surface* storage, const sp<IGraphicBufferProducer>& bufferProducer,
        bool controlledByApp, const sp<IBinder>& surfaceControlHandle)
        __asm__("_ZN7android7SurfaceC1ERKNS_2spINS_22IGraphicBufferProducerEEEbRKNS1_INS_7IBinderEEE");

extern "C" void wfdLegacySurfaceConstructor(
        Surface* storage, const sp<IGraphicBufferProducer>& bufferProducer,
        bool controlledByApp, const sp<IBinder>& surfaceControlHandle) {
    new (storage) Surface(bufferProducer, controlledByApp, surfaceControlHandle, std::nullopt);
}

namespace android::SurfaceComposerClientCompat {

sp<IBinder> createVirtualDisplay(const std::string& displayName, bool isSecure,
                               bool optimizeForPower, const std::string& uniqueId,
                               uid_t ownerUid, float requestedRefreshRate)
        __asm__("_ZN7android21SurfaceComposerClient20createVirtualDisplayERKNSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEbbS9_jf");

sp<IBinder> createVirtualDisplay(const std::string& displayName, bool isSecure,
                               bool optimizeForPower, const std::string& uniqueId,
                               uid_t ownerUid, float requestedRefreshRate) {
    return SurfaceComposerClient::createVirtualDisplay(displayName, isSecure, optimizeForPower,
                                                       uniqueId, ownerUid, true,
                                                       requestedRefreshRate);
}

}  // namespace android::SurfaceComposerClientCompat
