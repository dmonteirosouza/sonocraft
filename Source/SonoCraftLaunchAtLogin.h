// SPDX-License-Identifier: GPLv3-or-later WITH Appstore-exception
#pragma once

#include <juce_core/juce_core.h>

#if JUCE_MAC || JUCE_WINDOWS
namespace SonoCraftDesktop
{
inline constexpr auto closeToTrayKey = "closeToTray";
}

namespace SonoCraftLaunchAtLogin
{
enum class Status { unavailable, off, enabled, needsApproval };

#if JUCE_WINDOWS
inline constexpr auto registryValue = "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\SonoCraft";

inline juce::String command()
{
    return juce::File::getSpecialLocation(juce::File::currentExecutableFile).getFullPathName().quoted();
}

inline Status status()
{
    return juce::WindowsRegistry::valueExists(registryValue) ? Status::enabled : Status::off;
}

inline juce::Result setEnabled(bool enabled)
{
    if (enabled)
    {
        const auto executable = command();
        if (executable.length() > 260)
            return juce::Result::fail(TRANS("Move SonoCraft to a folder with a shorter path and try again."));
        if (!juce::WindowsRegistry::setValue(registryValue, executable))
            return juce::Result::fail(TRANS("Windows could not register SonoCraft for startup."));
    }
    else if (status() != Status::off && !juce::WindowsRegistry::deleteValue(registryValue))
    {
        return juce::Result::fail(TRANS("Windows could not remove SonoCraft from startup."));
    }

    return juce::Result::ok();
}
#else
Status status();
juce::Result setEnabled(bool enabled);
void openSystemSettings();
#endif
}
#endif
