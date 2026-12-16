#pragma once
#include "Patch.h"

namespace brophet
{
    const Bank& factoryPrograms();   // the 200 factory programs
    Patch initPatch();               // a plain starting sound
    Patch parsePatch (const char* name, const char* spec);   // "key=value ..." (keys: Patch.h field ids)
}
