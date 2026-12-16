#pragma once
#include <juce_core/juce_core.h>
#include "Patch.h"

// The user programs as readable JSON (kept in the plugin's saved state).
namespace brophet::patchfile
{
    juce::var toVar (const Patch&);
    Patch fromVar (const juce::var&);

    juce::String toJson (const Bank&);
    bool fromJson (const juce::String& text, Bank& out, juce::String& error);
}
