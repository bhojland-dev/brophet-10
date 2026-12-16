#include "PatchFile.h"

namespace brophet::patchfile
{
    namespace
    {
        float q (float v) { return std::round (juce::jlimit (0.0f, 1.0f, v) * 1000.0f) / 1000.0f; }
    }

    juce::var toVar (const Patch& p)
    {
        auto* o = new juce::DynamicObject();
        o->setProperty ("name", juce::String (p.name));
        for (const auto& f : floatFields()) o->setProperty (f.id, q (p.*(f.field)));
        for (const auto& f : boolFields()) o->setProperty (f.id, p.*(f.field));
        for (const auto& f : intFields()) o->setProperty (f.id, p.*(f.field));
        return juce::var (o);
    }

    Patch fromVar (const juce::var& v)
    {
        Patch p;
        p.name = v.getProperty ("name", "").toString().substring (0, 24).toStdString();
        for (const auto& f : floatFields()) p.*(f.field) = juce::jlimit (0.0f, 1.0f, (float) v.getProperty (f.id, p.*(f.field)));
        for (const auto& f : boolFields()) p.*(f.field) = (bool) v.getProperty (f.id, p.*(f.field));
        for (const auto& f : intFields()) p.*(f.field) = juce::jlimit (0, f.maxValue, (int) v.getProperty (f.id, p.*(f.field)));
        return p;
    }

    juce::String toJson (const Bank& bank)
    {
        auto* root = new juce::DynamicObject();
        root->setProperty ("format", "Brophet-10 programs");
        root->setProperty ("version", 1);
        juce::Array<juce::var> list;
        for (const auto& p : bank) list.add (toVar (p));
        root->setProperty ("programs", list);
        return juce::JSON::toString (juce::var (root), true);
    }

    bool fromJson (const juce::String& text, Bank& out, juce::String& error)
    {
        const auto v = juce::JSON::parse (text);
        if (v.getProperty ("format", "").toString() != "Brophet-10 programs") { error = "Not Brophet-10 programs"; return false; }
        const auto* list = v.getProperty ("programs", juce::var()).getArray();
        if (list == nullptr || list->size() != numPrograms) { error = "Does not hold 200 programs"; return false; }
        for (int i = 0; i < numPrograms; ++i) out[(size_t) i] = fromVar (list->getReference (i));
        return true;
    }
}
