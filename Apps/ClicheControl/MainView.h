#pragma once

#include <Glassier/UI.h>

namespace ClicheControl {

struct MainView {
    Glassier::UI::Element body() {
        using namespace Glassier::UI;

        return VStack(
            Center,
            12,
            Text("PP PRINT", 12),
            Text("Clichê Control", 32),
            Text("Gestão e rastreabilidade de clichês", 16),
            Text("Nova aplicação nativa sobre Glassier", 12));
    }
};

} // namespace ClicheControl
