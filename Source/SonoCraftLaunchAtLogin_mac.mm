// SPDX-License-Identifier: GPLv3-or-later WITH Appstore-exception
#import <ServiceManagement/ServiceManagement.h>
#import <AppKit/AppKit.h>
#include "SonoCraftLaunchAtLogin.h"

void setSonoCraftStatusItemLabel(void* handle)
{
    auto* item = (NSStatusItem*) handle;
    item.button.toolTip = @"SonoCraft";
    [item.button setAccessibilityLabel: @"SonoCraft"];
}

namespace SonoCraftLaunchAtLogin
{
Status status()
{
    if (@available(macOS 13.0, *))
    {
        switch (SMAppService.mainAppService.status)
        {
            case SMAppServiceStatusEnabled:          return Status::enabled;
            case SMAppServiceStatusRequiresApproval: return Status::needsApproval;
            default:                                return Status::off;
        }
    }

    return Status::unavailable;
}

juce::Result setEnabled(bool enabled)
{
    if (@available(macOS 13.0, *))
    {
        auto* service = SMAppService.mainAppService;
        NSError* error = nil;
        const auto success = enabled ? [service registerAndReturnError: &error]
                                     : [service unregisterAndReturnError: &error];
        if (success || (enabled && status() == Status::needsApproval))
            return juce::Result::ok();

        if (auto* description = error.localizedDescription.UTF8String)
            return juce::Result::fail(juce::String::fromUTF8(description));
    }

    return juce::Result::fail(TRANS("macOS could not update the login item for SonoCraft."));
}

void openSystemSettings()
{
    if (@available(macOS 13.0, *))
        [SMAppService openSystemSettingsLoginItems];
}
}
